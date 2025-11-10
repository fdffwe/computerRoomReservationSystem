#pragma once
#include<QWidget>
#include<QObject>
#include"iDatabase.h"

namespace Ui{
    class Student;
}



class Student : public QWidget{
    Q_OBJECT

public:
    explicit Student(IDatabase& db,QWidget *parent = nullptr);
    ~Student();
    
    void setName(QString name);
    void setId(int id);
    // 注销 ：
    void logout();
    // 查看我的预约
    void showSelfOrder();
    // 预约申请
    void reservateOrder();    

    // 查看我的预约
    void showAllOrder();

signals:
    void logoutSignal();



private:
    Ui::Student *ui;
    int id;
    QString name;
    IDatabase &m_db; 
};