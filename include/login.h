#pragma once 
#include<QObject>
#include<QDialog>
#include<QString>

class IDatabase;


namespace Ui{
    class Login;
}

// 问题： login 叉掉之后， 程序没有退出


class Login : public QDialog{
    Q_OBJECT

public: 
    // 强制注入构造：必须提供数据库实例
    // 默认参数，必须在右边： 这也是为什么有的东西 parent 参数位置不同的原因
    explicit Login(IDatabase &db,QDialog *parent = nullptr);
    ~Login();
    // 登录校验板块
    void verifyLogin();

signals:
    void verified(int id,QString name,int role);

public slots:

private: 
    Ui::Login *ui;
    IDatabase &m_db; // 引用是表示什么意思？？？

};
