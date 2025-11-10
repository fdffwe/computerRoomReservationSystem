#include "student.h"
#include "ui_student.h" // 回退：与文件名 student.ui 对应
#include "ui_reservateOrder.h" // 回退：与文件名 student.ui 对应

#include<QSqlTableModel>
#include<QDialog>
#include<QSqlQuery>
#include<QDebug>
#include<QDate>
#include<QMessageBox>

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



Student::Student(IDatabase& db,QWidget *parent)
    :QWidget(parent),ui(new Ui::Student),m_db(db){
    ui->setupUi(this);

    // 注销
    connect(ui->logoutButton,&QPushButton::clicked,this,&Student::logout);

    // 主页面： 所有预约信息
    auto * model = new QSqlTableModel(this,m_db.qtHandle());
    model -> setTable("order_info");
    model -> select();
    ui -> orderTableView -> setModel(model);

    // 拉伸
    auto *header = ui ->orderTableView->horizontalHeader();
    header -> setSectionResizeMode(QHeaderView::Stretch);
    // 选行 + 单选
    ui -> orderTableView -> setSelectionBehavior(QAbstractItemView::SelectRows);
    ui-> orderTableView ->setSelectionMode(QAbstractItemView::SingleSelection);
    // 不可修改
    ui -> orderTableView -> setEditTriggers(QAbstractItemView::NoEditTriggers);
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
    ui -> orderTableView -> setItemDelegateForColumn(colStatus,new StatusDelegate(ui->orderTableView));
    ui -> orderTableView -> setItemDelegateForColumn(colDateSlot,new TimeSlotDelegate(ui->orderTableView));

    connect(ui->showSelfOrderButton,&QPushButton::clicked,this,&Student::showSelfOrder);
    connect(ui->reservateButton,&QPushButton::clicked,this,&Student::reservateOrder);
    connect(ui->showAllOrderButton,&QPushButton::clicked,this,&Student::showAllOrder);
    

}


Student::~Student(){
    delete ui;
}

// 在 main 里面搞好的
void Student::setName(QString name){
    this-> name = name;
}

void Student::setId(int id){
    this -> id = id;
}

// 注销 ：
void Student::logout(){
    close();
    emit logoutSignal();
}

// 查看我的预约
void Student::showSelfOrder(){
    auto *model = qobject_cast<QSqlTableModel*>(ui -> orderTableView -> model());
    model -> setFilter(QString("user_id = %1").arg(this->id));
    model -> select();
}

// 查看所有预约
void Student::showAllOrder(){
    auto *model = qobject_cast<QSqlTableModel*>(ui -> orderTableView -> model());
    model -> setFilter("");
    model -> select();
}

// 预约申请
// 预约时间： 一周时间， 上下午区分
// 预约机房： 显示上下午分别剩余的位置

void Student::reservateOrder(){
    QDialog dig(this);
    Ui::ReservateOrderDialog ui2;
    ui2.setupUi(&dig);
    // 取消
    connect(ui2.cancleButton,&QPushButton::clicked,&dig,&QDialog::reject);

    // 房间下拉框
    QSqlQuery roomQuery("select room_id from room_info;");
    while(roomQuery.next()){
        int id = roomQuery.value("room_id").toInt();
        ui2.RoomcomboBox->addItem(QString("%1号房间").arg(id));
    }

    // 日期下拉框(今天开始算起的七天)
    QDate today = QDate::currentDate(); 
    for(int i = 0; i < 7 ; i ++ ) {
        auto nt = today.addDays(i);
        ui2.datecomboBox->addItem(nt.toString("yyyy-MM-dd"));
    }

    // 房间信息
    QString sql = "select  r.room_id ,r.capacity ,count(case when o.status = 1 then 1 end ) now , "
                "r.capacity - count(case when o.status = 1 then 1 end ) as remain_seat "
                "from room_info r  left join order_info o on r.room_id = o.room_id "
                "group by r.room_id;";
                    
    QSqlQueryModel * model = new QSqlQueryModel(this); 
    model -> setQuery(sql);
    ui2.roomInfotableView -> setModel(model);

    // 拉伸
    auto *header = ui2.roomInfotableView -> horizontalHeader();
    header -> setSectionResizeMode(QHeaderView::Stretch);
    // 选行 + 单行
    ui2.roomInfotableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui2.roomInfotableView->setSelectionMode(QAbstractItemView::SingleSelection);
    // 自定义表头 (QSqlTableModel 于 QSqlQueryModel 一样的， 只是没有了 fieldIndex)
    model -> setHeaderData(0,Qt::Horizontal,"房间号");
    model -> setHeaderData(1,Qt::Horizontal,"总座位");
    model -> setHeaderData(2,Qt::Horizontal,"已预约数");
    model -> setHeaderData(3,Qt::Horizontal,"剩余座位");


    // 查询
    // 0 表示全部，1 表示上午，2 表示下午
    // 查询信息:每个房间在对应时间段中剩余的位置
    auto refresh = [&](){
        int idRoom = ui2.RoomcomboBox->currentIndex();
        int idDate = ui2.datecomboBox->currentIndex();
        int idTimeSlot = ui2.timeSlotcomboBox->currentIndex();
        auto valRoom = QString(ui2.RoomcomboBox->itemText(idRoom)).left(1);
        QString valDate = ui2.datecomboBox->itemText(idDate);
        QString when = "";
        QString where = "";
        if(idRoom) where +=QString("where r.room_id = %1 ").arg(valRoom);
        if(idDate) when +=QString("and o.order_date = '%1' ").arg(valDate);
        if(idTimeSlot) when +=QString("and o.time_slot = %1 ").arg(idTimeSlot);
        // 动态查询
        QString sql = QString("select  r.room_id ,r.capacity ,count(case when o.status = 1 %1 then 1 end ) now , "
            "r.capacity - count(case when o.status = 1 %1 then 1 end ) as remain_seat "
            "from room_info r  left join order_info o on r.room_id = o.room_id "
            "%2 "
            "group by r.room_id;").arg(when).arg(where);
        qDebug() << sql;
        model ->setQuery(sql);
    };
    connect(ui2.datecomboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),refresh);
    connect(ui2.timeSlotcomboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),refresh);
    connect(ui2.RoomcomboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),refresh);



    // 预约
    connect(ui2.reservateButton,&QPushButton::clicked,[&](){
        int idRoom = ui2.RoomcomboBox->currentIndex();
        int idDate = ui2.datecomboBox->currentIndex();
        int idTimeSlot = ui2.timeSlotcomboBox->currentIndex();
        if(!idRoom||!idDate||!idTimeSlot){
            QMessageBox::information(&dig,"全选错误","请选择具体信息，进行预约");
            return;
        }
        QString valRoom = (ui2.RoomcomboBox->itemText(idRoom)).left(1);
        QString valDate = (ui2.datecomboBox->itemText(idDate));
        QString valTimeSlot = (idTimeSlot == 1 ? "1" : "2");
        // 没有多余的就得提示（没有多余的座位）
        if((model -> data(model ->index(0,3))).toInt() <= 0){
            QMessageBox::information(&dig,"提示","该房间已满，请选择其他房间");
            return ;
        }
        QString sql =QString("insert into order_info (user_id, room_id, order_date, time_slot) values(%1 , %2 , '%3' , %4);").arg(this->id).arg(valRoom).arg(valDate).arg(valTimeSlot);
        if(!m_db.execute(sql,{})){
            QMessageBox::warning(this,"警告","预约失败请重试");
            return ;
        }
        QMessageBox::information(this,"","预约成功");
        qDebug() << sql ;
    });


    dig.exec();
}







