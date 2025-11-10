#pragma once 
#include<QObject>
#include<QWidget>
#include<QString>
#include"iDatabase.h"

namespace Ui{
    class Manager;
}

class Manager : public QWidget{
    Q_OBJECT

public: 
    // 强制注入构造：必须提供数据库实例
    explicit Manager(IDatabase &db,QWidget *parent = nullptr);
    ~Manager();

    // 初始化 name 
    void setName(QString name);


    // 菜单主功能
    void logout();
    void showSelfInfo();

    // 分页面
    void showUserPage();
    void showRoomPage();
    void showOrderPage();
    
    // 主功能功能的细分
    void addUserAccount();
    void deleteUserAccount();
    
    void addRoom();
    void deleteRoom();

    void clearOrder();
    void setId(int id);


    
signals:
    void logoutSignal();


public slots:

private: 
    Ui::Manager *ui;
    IDatabase &m_db; // 引用是表示什么意思？？？
    QString name;
    bool userPageFlag =false;
    bool roomPageFlag =false;
    bool orderPageFlag =false;               
    int id;                           
};
