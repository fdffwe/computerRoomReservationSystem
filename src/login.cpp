#include "login.h"
#include "ui_login.h" 
#include "iDatabase.h" // 使用接口指针，不触发具体实现
#include<QComboBox>
#include<QLabel>
#include<QString>

#include<QDebug>
#include<QVariant>
#include<QMessageBox>

// 设计的就是非常的臃肿， 谁登录还要学号的，这只是一个信息，但不是登录选项

Login::Login(IDatabase &db,QDialog *parent) : QDialog(parent), ui(new Ui::Login),m_db(db){
    ui->setupUi(this); // 只调用一次
    // 登录
    ui->identitySelect->setCurrentIndex(2);
    connect(ui->loginButton,&QPushButton::clicked,[=](){
        verifyLogin();
    });
    // 退出
    connect(ui->logoutButton,&QPushButton::clicked,this,&QDialog::reject);
    
}

// LineEdit 怎么判断输入框的内容是否为空 ？
// 自定义控件，与业务的逻辑层，是要放在同一文件夹，还是怎么放 ？？？




void Login::verifyLogin(){
    // 读取文本框中的信息： 
    QString name = ui->userNameLabel->text();
    QString pwd = ui->userPasswordLabel->text();
    int role = ui->identitySelect->currentIndex();
    
    // 登录的功能是可以了： 
    // 额外添加提示功能
    // 1. 不能为空  ：
    // 2. 用户名或密码错误提示  ：OK


    if(m_db.verifyUser(name,pwd,role)){
        // 发送 verified(int) 信号，原来写成 emit(role); 只是一个空表达式，信号不会被发射
        // 整个过程了解： emit 以后，会优先执行： 信号与槽 ， 执行完以后才回来
        QString sql = "select user_id from user_info where account = ?";
        auto res = m_db.query(sql,{name});
        int id = res[0]["user_id"].toInt();
        emit verified(id,name,role);
        accept();
    }
    else{
        QMessageBox::critical(this,"登录失败","用户名或密码错误");
    }

}



Login::~Login() {
    delete ui;
}