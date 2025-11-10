#include"myDatabase.h"

#include<QDebug>

using Row = QMap<QString, QVariant>; // 表示每一个 子段，及其对应的值

MyDatabase::MyDatabase() = default;
MyDatabase::~MyDatabase() {
    disconnect();
}


void MyDatabase::setConnectionInfo(const QString &host,const QString &user,
const QString &database,const QString &password,int port) {
    m_database=database;
    m_host = host; 
    m_password = password;
    m_user = user;
    m_port = port;
    // qDebug() << port ;
}

//  这个数据库对象是一个句柄： 生命周期是底层管理的，我们只是使用（除非remove）
bool MyDatabase::connect() {
    if(isConnected()) return true;
    m_db = QSqlDatabase::addDatabase("QMYSQL"); // 连接名字，就暂时默认把
    m_db.setHostName(m_host);
    m_db.setPort(m_port);
    m_db.setUserName(m_user);
    m_db.setPassword(m_password);
    m_db.setDatabaseName(m_database);
    
    if(!m_db.open()){
        m_error = m_db.lastError().text();
        return false;
    }
    return true;
}


bool MyDatabase::isConnected() const {
    // isValid 表示的是这个对象是合法的（绑定里驱动）
    // isOpen 表示的是否成功的连接到数据库 （一般是这一个就好了）
    return m_db.isValid() && m_db.isOpen();
}


void MyDatabase::disconnect() {
    if(QSqlDatabase::contains()){
        if(m_db.isOpen()) m_db.close();
        QString tmpName = m_db.connectionName(); // 因为 m_db 就要不存在了
        m_db = QSqlDatabase();  // 让 m_db 失效， 都是之前的没有删除
        QSqlDatabase::removeDatabase(tmpName);
    }
}



QVector<Row> MyDatabase::query(const QString &sql,
const QVector<QVariant> &args) {
    // row 是 map 实现的， 一行结果： 就是由多个键值对组成的
    // 把每一个 row 放进 vector 中， 就可以放回多行结果了
    QVector<Row> result;
    if(!isConnected()){
        m_error = "未连接" ;
        return result;
    }
    QSqlQuery query(m_db);
    if(!query.prepare(sql)){
        m_error = query.lastError().text();
        return result;
    }
    for(int i=0 ; i<args.size(); i++){
        query.bindValue(i,args[i]);
    }
    if(!query.exec()){
        m_error = query.lastError().text();
        return result;
    }
    while(query.next()){
        QSqlRecord res = query.record();
        int count = res.count();
        Row row;
        for(int i = 0; i<count; i++){
            row.insert(res.fieldName(i),res.value(i));
        }
        result.push_back(row);
    }
    // qDebug() <<  args[0];
    if(args.size()) qDebug() <<args[0];
    return result;
}


bool MyDatabase::execute(const QString &sql,
const QVector<QVariant> &args) {
    QSqlQuery query(m_db);
    if(!query.prepare(sql)){
        m_error = query.lastError().text();
        return false;
    }
    for(int i=0 ; i<args.size(); i++){
        query.bindValue(i,args[i]);
    }
    if(!query.exec()){
        m_error = query.lastError().text();
        return false;
    }
    return true;
}

QString MyDatabase::lastError() const {
    return m_error;
}

bool MyDatabase::verifyUser(const QString &name ,const QString &pwd,const int &role ){
    auto res=query("select * from user_info where account = ? and pwd = ? and role = ?",{name,pwd,role});
    return res.size();
}

// 得到自己信息
QVector<QMap<QString,QVariant>> MyDatabase::getSelfInfo(QString name){

    QString sql = "select * from user_info where account = ?;"; 
    QVector<Row> res = query(sql,{name});
    return res;
}

// account 
QVector<Row> MyDatabase::getAccountInfo(){
    QString sql = "select * from user_info ;"; 
    QVector<Row> res = query(sql,{});
    qDebug() << "成功进来查询部分";
    qDebug() << res.size();
    for(auto record : res){
        qDebug() << record ;
    }
    return res;
}


QSqlDatabase& MyDatabase::qtHandle(){
    return m_db;
}

