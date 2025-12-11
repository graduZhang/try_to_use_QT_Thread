#ifndef WORKER_H
#define WORKER_H
#include<QDebug>
#include<QTimer>
#include<QObject>
#include<QThread>
// 子类，用于线程中执行，期间会用到主线程类中的槽函数
class Controller;

class Worker: public QObject
{
    Q_OBJECT
public:
    explicit Worker(QObject *parent = nullptr);
    ~Worker();
    QTimer* delay = nullptr;
    bool m_running = false;
public slots:
    void startWorking();                 // 开始工作（在子线程中执行）
    void stopWorking();                  // 停止工作
signals:
    void finished(QString);          // 完成信号
    void timerCreated();            // 计时器创建完成信号

};

#endif // WORKER_H
