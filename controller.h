#ifndef CONTROLLER_H
#define CONTROLLER_H
#include<QDebug>
#include<QTimer>
#include<QObject>
#include<QThread>
class Worker;// 事先声明避免重复包含
class Controller:public QObject
{
    Q_OBJECT
public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller();
    Worker *m_worker;
    QThread *m_workerThread;
    void startThread();
    void stopworking();
public slots:
    void handleTimeoutFromWorker();
    void handleWorkerFinished(QString msg);
private:
    int p = 0; // 记录子线程发射的运行结束信号
};

#endif // CONTROLLER_H
