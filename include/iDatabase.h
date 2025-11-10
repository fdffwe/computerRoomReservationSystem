#pragma once
// 纯接口: 定义数据库操作抽象，不包含任何具体实现，也不做多线程处理。
// 使用者可根据需要继承该接口并用任意底层库(QSqlDatabase / libpq / mysqlclient 等)实现。

#include <QString>
#include <QVariant>
#include <QVector>
#include <QMap>

#include<QSqlRecord>
#include<QSqlDatabase>

// 行记录: 列名 -> 值
// 约定: query 返回的 QVector<Row> 中每个 Row 代表一行，键为列名，值为对应字段内容。
class IDatabase{
public:
    using Row = QMap<QString, QVariant>; // 表示每一个 子段，及其对应的值

    virtual ~IDatabase() = default; // 采用默认的析构函数， 必须是虚的，这样才会调用派生类的析构

    // 设置连接参数（可在 connect() 前反复调用覆盖）
    virtual void setConnectionInfo(const QString &host,const QString &user,
                                   const QString &database,const QString &password,int port = 0 ) = 0;

    // 建立连接
    virtual bool connect() = 0;

    // 断开连接
    virtual void disconnect() = 0;

    // 是否已连接
    virtual bool isConnected() const = 0;

    // 执行查询语句，返回结果集；params 用于占位符绑定（如 ? 或 :name）
    virtual QVector<Row> query(const QString &sql,
                               const QVector<QVariant> &params = {}) = 0;

    // 执行非查询语句(INSERT/UPDATE/DELETE/DDL 等)，成功返回 true
    virtual bool execute(const QString &sql,
                         const QVector<QVariant> &params = {}) = 0;


    // 返回最近一次失败操作的错误描述，成功时可返回空字符串
    virtual QString lastError() const = 0;

    // 用户的功能性操作
    virtual bool verifyUser(const QString &name ,const QString &pwd,const int &role) = 0;

    // 返回个人信息
    virtual QVector<Row> getSelfInfo(QString name) = 0;

    // 返回账号信息
    virtual QVector<Row> getAccountInfo() = 0;
    
    // 最屎的代码： 依赖泄漏
    virtual QSqlDatabase& qtHandle() = 0;



    
protected:
    // 受保护的默认构造，禁止直接实例化，仅允许派生类构造
    IDatabase() = default;

    // 禁止拷贝，允许派生类自己定义移动（若需要）
    IDatabase(const IDatabase &) = delete;
    IDatabase &operator=(const IDatabase &) = delete;
};