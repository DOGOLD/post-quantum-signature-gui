#include "mainwindow.h" 
#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    MainWindow w; // 创建窗口对象
    w.resize(600, 400); // 设置窗口大小
    w.show(); // 显示窗口
    return a.exec();
}