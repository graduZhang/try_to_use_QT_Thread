#include "controller.h"
#include "worker.h"
Controller::Controller(QObject *parent)
{
    m_workerThread = new QThread(this);
    m_worker = new Worker(); // 在这里已经创建了m_worker，对应的构造函数中需要创建的对象也跟着一起创建了，但是现在还没有移动到线程，
    // 也就是说，m_worker的构造函数中创建的对象本质上还是主线程中创建的。如果需要线程内操作构造函数中创建的对象会引发跨线程错误
    m_worker->moveToThread(m_workerThread);

    // 关键修改：将worker的timeout信号连接到controller的槽函数
    // 由于worker在子线程，controller在主线程，这个连接会自动是队列连接
//    connect(m_worker->delay, &QTimer::timeout, this, &Controller::handleTimeoutFromWorker);
    // 等待定时器创建后再连接
    connect(m_worker, &Worker::timerCreated, this, [this](){
        connect(m_worker->delay, &QTimer::timeout, this, &Controller::handleTimeoutFromWorker);
    });
    connect(m_worker, &Worker::finished, this, &Controller::handleWorkerFinished);
    // 线程结束，自行释放
    connect(m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(m_workerThread, &QThread::started, m_worker, &Worker::startWorking);
}
Controller::~Controller()
{
    if(m_workerThread && m_workerThread->isRunning())
    {
        m_workerThread->quit();
        m_workerThread->wait();
    }
}
void Controller::startThread()
{
    m_worker->m_running = true;
    m_workerThread->start();
}
void Controller::handleWorkerFinished(QString msg)
{
    qDebug()<<msg;
}
void Controller::handleTimeoutFromWorker()
{
    p++;
    qDebug()<<"计时已结束"<<p;
}
void  Controller::stopworking()
{
//    if (m_worker)
//    {
//        m_worker->stopWorking();
//    }
    // 避免主线程直接调用子线程的方法
    if (m_worker)
    {
        QMetaObject::invokeMethod(m_worker, "stopWorking", Qt::QueuedConnection);
    }
}
