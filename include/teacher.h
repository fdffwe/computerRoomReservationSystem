#pragma once
#include<QWidget>
#include<QObject>
#include"iDatabase.h"

namespace Ui{
    class Teacher;
}



class Teacher : public QWidget{
    Q_OBJECT

public:
    explicit Teacher(IDatabase& db,QWidget *parent = nullptr);
    ~Teacher();
    void setName(QString name);
    void setId(int id);
    // 注销 ：
    void logout();
    void verifycation();


signals:
    void logoutSignal();


private:
    Ui::Teacher *ui;
    QString name;
    int id; 
    IDatabase &m_db; 
};