#include "worker.h"
Worker::Worker(QObject *parent)
{
//    delay = new QTimer(this); // 在这里创建就会有跨线程操作计时器变量的问题

}
Worker::~Worker()
{
//    if(delay != nullptr)
//    {
//        delete delay;
//        delay = nullptr;
//    }
}
void Worker::startWorking()
{
    delay = new QTimer(this);
    emit timerCreated();
    // 稍作延时避免执行过快导致主线程没有成功连接信号槽
    QThread::msleep(100);
    if(m_running)
    {
        // 每秒触发超时信号进入处理函数
        delay->start(500);
    }
}
void Worker::stopWorking()
{
    delay->stop();
    emit finished("计时器关停!");
    if(delay != nullptr)
    {
        delete delay;
        delay = nullptr;
    }
}
