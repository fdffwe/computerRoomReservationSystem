#include <QtTest/QtTest>
#include "login.h"
#include "myDatabase.h"


class TestLogin: public QObject {
    Q_OBJECT
private slots:
    void construct_destruct() {
         MyDatabase db;
        db.setConnectionInfo("localhost","root","test","11111111",0);
        if(db.connect()){
            qDebug() << "连接成功" ;
        }
        else{
            qDebug() << "连接失败" ;
        }
        Login login(nullptr,db);
        // 支持两种方式显示界面：
        // 1. 环境变量 SHOW_UI=1
        // 2. 运行参数 --show （通过 qApp->arguments() 检测）
        const QStringList args = QCoreApplication::arguments();
        bool show = qEnvironmentVariableIsSet("SHOW_UI") || args.contains("--show");
        int durationMs = 200000; // 默认停留 2 秒
        QByteArray durEnv = qgetenv("SHOW_UI_DURATION");
        if(!durEnv.isEmpty()) {
            bool ok=false; int v = QString::fromLatin1(durEnv).toInt(&ok); if(ok && v>0) durationMs = v;
        }

        if(show) {
            login.show();
            QTest::qWaitForWindowExposed(&login, 200000);
            QVERIFY(login.isVisible());
            QTest::qWait(durationMs); // 停留指定时间
        }

        QVERIFY(true);
    }
};

QTEST_MAIN(TestLogin)
#include "test_login.moc"
