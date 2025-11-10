#include "manager.h"
#include "ui_manager.h"
#include "ui_addUser.h"
#include "ui_addRoom.h"


#include<QMessageBox>
#include<QSqlTableModel>


// user_info 中的 role ，对 col 的重载（QSqlTableMoel）, 使得可以按照枚举值显示内容
#include <QStyledItemDelegate>
#include <QComboBox> // 如果后面要做可编辑下拉
namespace {
    class RoleDelegate : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;
        QString displayText(const QVariant &value, const QLocale &) const override {
            switch (value.toInt()) {
                case 0: return "学生";
                case 1: return "老师";
                case 2: return "管理员";
                default: return QString("未知(%1)").arg(value.toInt());
            }
        }
    };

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




// 构造 
Manager::Manager(IDatabase &db,QWidget *parent) 
    : QWidget(parent), ui(new Ui::Manager), m_db(db){
    ui->setupUi(this);
    // 默认页面
    ui->managerStackedWidget->setCurrentIndex(0);
    // 页面切换
    connect(ui->showRoomInfo,&QPushButton::clicked,this,&Manager::showRoomPage);
    connect(ui->showUserInfo,&QPushButton::clicked,this,&Manager::showUserPage);
    connect(ui->showOrderInfo,&QPushButton::clicked,this,&Manager::showOrderPage);
    // 注销
    connect(ui->logoutButton,&QPushButton::clicked,this,&Manager::logout);
    // 我的信息
    connect(ui->showSelfButton,&QPushButton::clicked,this,&Manager::showSelfInfo);
    // 返回按钮
    connect(ui->backButton1,&QPushButton::clicked,[&](bool){
        ui->managerStackedWidget->setCurrentIndex(0);
    });
    connect(ui->backButton2,&QPushButton::clicked,[&](bool){
        ui->managerStackedWidget->setCurrentIndex(0);
    });
    connect(ui->backButton3,&QPushButton::clicked,[&](bool){
        ui->managerStackedWidget->setCurrentIndex(0);
    });
}

void Manager::setName(QString name){
    this->name = name;
}

// 注销 ：
void Manager::logout(){
    close();
    emit logoutSignal();
}

// 我的信息
void Manager::showSelfInfo(){
    auto vct = m_db.getSelfInfo(name);
    auto res = vct[0];                                                                                 
    QString name = res["account"].toString();
    int role = res["role"].toInt();
    int id = res["user_id"].toInt();
    QVector<QString>identity({"学生","老师","管理员"});
    QString text = QString("id(%1) \n 用户名(%2) \n 角色(%3)").arg(id).arg(name).arg(identity[role]);
    QMessageBox::about(this,"我的信息",text);
}

// 查看账号
void Manager::showUserPage(){
    // 产生 bug 的原因，不会因为你走了，就结束了
    // 创建了这个 Page ，他就一直存在了（返回又进来的时候，就是多次调用了）
    // 直接把 Page 的构造放在，构造函数中，这样再怎么调用，都只会连接一次

    ui->managerStackedWidget->setCurrentIndex(1);

    // 最多调用一次
    if(userPageFlag) return;
    userPageFlag = true;

    // 待实现： 修改信息， 添加信息
    auto vct = m_db.getAccountInfo();

    // 最屎代码， 处理需要大量东西，暂时不管了
    QSqlTableModel *model = new QSqlTableModel(this,m_db.qtHandle());
    model -> setTable("user_info");
    model -> select();
    model -> setEditStrategy(QSqlTableModel::OnFieldChange);

    // 这个代码只是给我们的表头增加别名
    // 并不能够按照我们自己想要的去展示信息：（比如依据 0，1，2 显示学生之类的）
    int colId = model -> fieldIndex("user_id");
    int colAccount = model -> fieldIndex("account");
    int colRole = model -> fieldIndex("role");
    int colPwd = model -> fieldIndex("pwd");
    model -> setHeaderData(colId, Qt::Horizontal,tr("ID"));
    model -> setHeaderData(colAccount, Qt::Horizontal,tr("用户名"));
    model -> setHeaderData(colRole, Qt::Horizontal,tr("角色"));
    // 显示视图    
    ui->accountInfotableView->setModel(model);
    // 只是隐藏，但还是会查询的，希望减少查询需要其他额外操作的
    ui->accountInfotableView->setColumnHidden(colPwd,true);
    // 重载的 colRole 的（但是修改还是只能数字）
    ui -> accountInfotableView -> setItemDelegateForColumn(colRole,new RoleDelegate(ui->accountInfotableView));
    // 不可修改
    ui->accountInfotableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    
    // 自定义 colRole 的展示 （delegate 搞一个代表（重载））
    // 视图额外美化
    auto *header = ui->accountInfotableView->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Stretch);
    ui->accountInfotableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->accountInfotableView->setSelectionMode(QAbstractItemView::SingleSelection);


    // 添加账户
    connect(ui->addUserButton,&QPushButton::clicked,this,&Manager::addUserAccount);

    // 删除账户
    connect(ui->deleteUserButton,&QPushButton::clicked,this,&Manager::deleteUserAccount);
}



void Manager::addUserAccount(){
    QDialog add(this);
    Ui::AddUser ui2;
    ui2.setupUi(&add);
    
    connect(ui2.cancleButton,&QPushButton::clicked,&add,&QDialog::reject);

    connect(ui2.addButton,&QPushButton::clicked,[&](){
        QString name = ui2.userNameLabel->text();
        QString pwd = ui2.userPasswordLabel->text();
        int role = ui2.identitySelect->currentIndex();
        QString sql = "select * from user_info where account = ?";
        auto res = m_db.query(sql,{name});
        if(res.isEmpty()){
            // 在 model 中插入数据
            auto *model = qobject_cast<QSqlTableModel*>(ui->accountInfotableView->model());
            // 得到表的结构
            QSqlRecord newRow = model -> record();
            newRow.setValue("account",name);
            newRow.setValue("pwd",pwd);
            newRow.setValue("role",role);
            model -> insertRecord(-1,newRow);
            model -> select();
            add.accept();
            return;
        }
        QMessageBox::critical(&add,"添加失败","改用户名已存在！");
    });
    add.exec();
}

void Manager::deleteUserAccount(){
    // 拿到模型
    auto *model = qobject_cast<QSqlTableModel*>(ui->accountInfotableView->model());
    
    // 选中的行
    auto sel = ui->accountInfotableView->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, "提示", "请先选中一行再删除。");
        return;
    }

    int row = sel.first().row(); // 单选模式下就取第一个
    // 可选：确认一下
    if (QMessageBox::question(this, "确认删除", "确定要删除选中这条记录吗？") != QMessageBox::Yes){
        return;
    }
    // 删除
    if (!model->removeRow(row)) {
        QMessageBox::critical(this, "失败", "删除行失败(模型层)。");
        return;
    }
    else model -> select();
}


void Manager::showRoomPage(){
    ui->managerStackedWidget->setCurrentIndex(2);

    if(roomPageFlag) return ;
    roomPageFlag = true;

    QSqlTableModel * model = new QSqlTableModel(this,m_db.qtHandle());
    model -> setTable("room_info");
    model -> select();
    ui -> roomInfotableView ->setModel(model);
    // 自适应: 拉伸
    auto * header = ui -> roomInfotableView -> horizontalHeader();
    header -> setSectionResizeMode(QHeaderView::Stretch);
    // 给表头设置别名
    int colId = model -> fieldIndex("room_id");
    int colCapacity = model -> fieldIndex("capacity");
    model -> setHeaderData(colId,Qt::Horizontal,tr("房间号"));
    model -> setHeaderData(colCapacity,Qt::Horizontal,tr("电脑数量"));
    // 设置整行选取 ---> 方便整行删除（行为）
    ui->roomInfotableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    // 设置只能选一行（模式）
    ui->roomInfotableView->setSelectionMode(QAbstractItemView::SingleSelection);

    // 设置 field 修改
    model -> setEditStrategy(QSqlTableModel::OnFieldChange);
    // 设置主键不可修改！！！
    
    // 删除所选行：
    connect(ui->deleteRoomButton,&QPushButton::clicked,this,&Manager::deleteRoom);


    // 添加房间信息：
    connect(ui->addRoomButton,&QPushButton::clicked,this,&Manager::addRoom);
}

void Manager::addRoom(){
    QDialog add(this); // 临时的，用 this ，为了显示
    Ui::AddRoom ui2;
    ui2.setupUi(&add);
    

    // 这个信号，就是结束这个窗口，并且发出一个 reject 信号
    connect(ui2.cancleButton,&QPushButton::clicked,&add,&QDialog::reject);


    connect(ui2.addButton,&QPushButton::clicked,[&](){
        // room_id 已存在
        QString id = ui2.roomIdLineEdit->text();
        QString capacity = ui2.capacityLineEdit->text();
        QString sql = "select * from room_info where room_id = ?";
        auto res = m_db.query(sql,{id});
        if(!res.empty()){
            QMessageBox::critical(this,"提示","该房间已存在");
            return;
        }
        auto *model = qobject_cast<QSqlTableModel*>(ui->roomInfotableView->model());
        // 得到表结构
        QSqlRecord record = model -> record(); 
        record.setValue("room_id",id);
        record.setValue("capacity",capacity);
        // 添加失败了，可不能结束程序啊
        if(!model -> insertRecord(-1,record)){
            QMessageBox::information(&add,"提示","添加失败");
            // 仅仅一个 return 是结束不了程序的
            return;
        }
        model -> select();
        add.accept();
    });

    add.exec();

}

void Manager::deleteRoom(){
    auto *model = qobject_cast<QSqlTableModel*>(ui->roomInfotableView->model());
    auto sel = ui -> roomInfotableView -> selectionModel() -> selectedRows();
    if(sel.empty()){
        QMessageBox::critical(this,"提示","请选择一行需要删除的数据");
        return;
    }
    if(QMessageBox::question(this,"","")!=QMessageBox::Yes){
        return ;
    }
    // sel 是一个 QList 容器，里面包含： QModeIndex
    int row = sel.first().row();

    if(!model -> removeRow(row)){
        QMessageBox::critical(this,"失败","删除失败");
        return;
    }
    else{
        model -> select();
    }
}

void Manager::showOrderPage(){
    ui->managerStackedWidget->setCurrentIndex(3);

    if(orderPageFlag) return ;
    orderPageFlag = true;

    auto *model = new QSqlTableModel(this,m_db.qtHandle());
    model -> setTable("order_info");
    model -> select();
    ui -> orderTableView -> setModel(model);

    // 拉伸
    auto *header = ui->orderTableView->horizontalHeader();
    header -> setSectionResizeMode(QHeaderView::Stretch);
    // 选行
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



    connect(ui->clearButton,&QPushButton::clicked,this,&Manager::clearOrder);

}

void Manager::clearOrder(){

    if(QMessageBox::question(this,"提示","确定需要清空嘛")!=QMessageBox::Yes) return;

    QString sql = "delete from order_info";
    if(!m_db.execute(sql,{})){
        QMessageBox::information(this,"提示","清空失败");
    }
    auto *model = qobject_cast<QSqlTableModel*>(ui->orderTableView->model());
    model -> select();
}


void Manager::setId(int id){
    this -> id = id;
}


Manager::~Manager(){
    delete ui;
}