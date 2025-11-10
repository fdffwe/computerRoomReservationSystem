#pragma once
#include"iDatabase.h"
#include<QSqlDatabase>
#include<QSqlQuery>
#include<QSqlError>
#include<QSqlRecord>
#include<QVector>

#include<QDebug>

class MyDatabase : public IDatabase{

public: 
    MyDatabase(); // 为什么不需要重载，生成对象的时候，调用的是自己的构造函数
    ~MyDatabase() override; // 为什么需要重载，因为我要调用自己的析构函数 （因为可能回事基类指针指向： 我这个）（不能有对象，但是有指针）

    // 引用快一点， const 修饰表示： 只读，不修改 的规范
    void setConnectionInfo(const QString &host,const QString &user,
        const QString &database,const QString &password,int port = 3603) override;

    bool connect() override;

    void disconnect() override;

    // “const 成员函数 = this 指针是 const X*，只能读普通成员，能改 mutable 成员，不能调用非 const 成员函数。”
    bool isConnected() const override;

    QVector<Row> query(const QString &sql,const QVector<QVariant> &arg = {}) override;

    bool execute(const QString &sql,const QVector<QVariant> &arg = {}) override;

    QString lastError() const override;

    // 登录时： 校验用户信息，并返回 用户类型
    bool verifyUser(const QString &name ,const QString &pwd,const int &role) override;


    // 管理员：
    QVector<QMap<QString,QVariant>> getSelfInfo(QString name) override;

    QVector<Row> getAccountInfo() override;

    QSqlDatabase& qtHandle() override;


    

private:
    QString m_host ;
    QString m_user ;
    QString m_password ;
    QString m_database ;
    int m_port;
    QString m_error;
    QSqlDatabase m_db;
    // QString m_connectionName; 一般是不会用的，只有在需要构造特殊的名字规则才要

};



