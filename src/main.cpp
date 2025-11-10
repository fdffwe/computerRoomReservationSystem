#include <QApplication>
#include"login.h"
#include"myDatabase.h"
#include<QDebug>

#include"manager.h"
#include"student.h"
#include"teacher.h"



// 登录界面： 一般都是用 QDialog , 因为它有 模态，可以阻塞后面的 事件
// 实现 login 调用其他的 ui 界面的方法： 
// 不能在内部实现， 简单的if else (main),  信号与槽的应用（方便一点，不用很多的if else）

// 登录界面： 如果想要实现





int main(int argc, char * argv[]){
    QApplication app(argc,argv);
    MyDatabase db;
    db.setConnectionInfo("localhost","root","test","11111111",0);
    if(db.connect()){
        qDebug() << "连接成功" ;
    }
    else{
        qDebug() << "连接失败" ;
    }

    Login login(db); // 强制注入构造
    Manager *manager = nullptr;
    Student *student = nullptr;
    Teacher *teacher = nullptr;
    // Teacher tea
    
    // 写在外面是为了解耦
    // login
    QObject::connect(&login,&Login::verified,[&](int id,QString name,int role){

        switch (role){
            case 0:{
                student = new Student(db);
                student->setName(name);
                student->setId(id);
                student->show();
                QObject::connect(student,&Student::logoutSignal,[&](){
                    login.show();
                });
            }
                break;
            case 1:{
                teacher = new Teacher(db);
                teacher->setName(name);
                teacher->setId(id);
                teacher->show();
                QObject::connect(teacher,&Teacher::logoutSignal,[&](){
                    login.show();
                });
            }
                break;
            case 2:{
                // Manager manager(db);  // 一个栈空间，虽然有循环事件，但是出了这个表达式，就被释放了
                manager = new Manager(db);
                manager->setName(name);
                manager->setId(id);
                manager->show();
                QObject::connect(manager,&Manager::logoutSignal,[&](){
                    login.show();
                });
                break;
            }
            default:
                break;
        }
    });
    login.show();
    return app.exec();
       
}