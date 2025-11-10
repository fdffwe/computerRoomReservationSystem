#include "teacher.h"
#include "ui_teacher.h"

#include<QSqlTableModel>
#include<QMessageBox>
#include<QDebug>

#include <QStyledItemDelegate>
#include <QComboBox> // 如果后面要做可编辑下拉
namespace {

    class StatusDelegate : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;
        QString displayText(const QVariant &value, const QLocale &) const override {
            switch (value.toInt()) {
                case 0: return "已取消";
                case 1: return "已预约";
                case 2: return "待审核";
                case 3: return "已拒绝";
                default: return QString("未知(%1)").arg(value.toInt());
            }
        }
    };

    class TimeSlotDelegate : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;
        QString displayText(const QVariant &value, const QLocale &) const override {
            switch (value.toInt()) {
                case 1: return "上午";
                case 2: return "下午";
                default: return QString("未知(%1)").arg(value.toInt());
            }
        }
    };
}


Teacher::Teacher(IDatabase& db,QWidget *parent)
    : m_db(db),ui(new Ui::Teacher),QWidget(parent){
    ui -> setupUi(this);

    // 注销
    connect(ui->logoutButton,&QPushButton::clicked,this,&Teacher::logout);
     // 主页面： 所有预约信息
    auto * model = new QSqlTableModel(this,m_db.qtHandle());
    model -> setTable("order_info");
    model -> select();
    ui -> ordertableView -> setModel(model);

    // 拉伸
    auto *header = ui ->ordertableView->horizontalHeader();
    header -> setSectionResizeMode(QHeaderView::Stretch);
    // 选行 + 单选
    ui -> ordertableView -> setSelectionBehavior(QAbstractItemView::SelectRows);
    ui-> ordertableView ->setSelectionMode(QAbstractItemView::SingleSelection);
    // 不可修改
    ui -> ordertableView -> setEditTriggers(QAbstractItemView::NoEditTriggers);
    // 自定义别名
    int colOrderId = model -> fieldIndex("order_id");
    int colOrderDatetime = model -> fieldIndex("order_datetime");
    int colUserId = model -> fieldIndex("user_id");
    int colRoomId = model -> fieldIndex("room_id");
    int colStatus = model -> fieldIndex("status");
    int colDate = model -> fieldIndex("order_date");
    int colDateSlot = model -> fieldIndex("time_slot");
    model -> setHeaderData(colOrderId,Qt::Horizontal,tr("订单编号"));
    model -> setHeaderData(colOrderDatetime,Qt::Horizontal,tr("订单日期"));
    model -> setHeaderData(colUserId,Qt::Horizontal,tr("用户ID"));
    model -> setHeaderData(colRoomId,Qt::Horizontal,tr("房间ID"));
    model -> setHeaderData(colStatus,Qt::Horizontal,tr("状态"));
    model -> setHeaderData(colDate,Qt::Horizontal,tr("预约日期"));
    model -> setHeaderData(colDateSlot,Qt::Horizontal,tr("时间段"));

    // 重载
    ui -> ordertableView -> setItemDelegateForColumn(colStatus,new StatusDelegate(ui->ordertableView));
    ui -> ordertableView -> setItemDelegateForColumn(colDateSlot,new TimeSlotDelegate(ui->ordertableView));

    connect(ui->verifycationButton,&QPushButton::clicked,this,&Teacher::verifycation);
    
}

Teacher::~Teacher(){
    delete ui;
}

// 在 main 里面搞好的
void Teacher::setName(QString name){
    this-> name = name;
}

void Teacher::setId(int id){
    this -> id = id;
}

// 注销 ：
void Teacher::logout(){
    close();
    emit logoutSignal();
}

void Teacher::verifycation(){
    if(!ui -> ordertableView -> selectionModel() -> hasSelection()){
        QMessageBox::information(this,"提示","请选择需要选择的行");
        return;
    }
    auto *model = qobject_cast<QSqlTableModel*>(ui -> ordertableView -> model());
    int row = ui -> ordertableView -> selectionModel() -> selectedRows().first().row();

    int orderId = model ->data(model->index(row,0)).toInt();
    int status = model ->data(model->index(row,5)).toInt();
    QString orderDate = model ->data(model->index(row,3)).toString();
    int timeSlot = model ->data(model->index(row,4)).toInt();
    int roomId = model ->data(model->index(row,2)).toInt();
    if(status != 2){
        QMessageBox::information(this,"提示","该预约已结束");
        return;
    }

    // 当前 时间段， 该房间的剩余容量
    


    QString sql1 = QString("select "
            "r.capacity - count(case when o.status = 1 and order_date = '%1' and time_slot = %2  then 1 end ) as remain_seat "
            "from room_info r  left join order_info o on r.room_id = o.room_id "
            "where r.room_id = %3 "
            "group by r.room_id;").arg(orderDate).arg(timeSlot).arg(roomId);
        
    QString sql2 = QString("update order_info set status = ? where order_id = %1").arg(orderId);

    auto res = (m_db.query(sql1,{}))[0];
    auto remainSeat = res["remain_seat"].toInt();
    qDebug() << remainSeat;

    if(remainSeat <= 0){
        QMessageBox::information(this,"提示","该房间已满，预约已拒绝");
        m_db.execute(sql2,{3});
        model -> select();
        return;
    }

    if(m_db.execute(sql2,{1})){
        QMessageBox::information(this,"提示","审核成功");
        model -> select();
        return;
    }
    // 注意信息的处理： 因为学生预约的时候，不会立即通过
    // 但是在老师审核的时候，是需要注意的， 没有位置的时候，是不可以修改的
}
