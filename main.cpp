#include "widget.h"
#include"controller.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    Widget w;
//    w.show();
    QTimer *time;
    time = new QTimer();
    int i = 0;
    // 主函数中调用controller类，
    // controller类启动worker类
    // worker类调用controller的槽函数
    Controller control;
    control.startThread();  // 添加这行启动工作
    QObject::connect(time, &QTimer::timeout, [&control, &i,&time](){
        qDebug() << "主循环进行中" << i << "...";
        i++;
        if(i > 20) {
            control.stopworking();
            time->stop();
        }
    });
    time->start(100);  // 每100ms触发一次
    // 添加停止逻辑
    QThread::msleep(2000);  // 等待worker停止
    return a.exec();
}
