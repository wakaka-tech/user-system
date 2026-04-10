#include "module/loginReg/LoginRegDlg.h"
#include <QtWidgets/QApplication>
#include <QObject>  
#include<QFile>
#include"module/mainWindow/ControllerCenter.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFile file(":/Resource/style.css");
    if (file.open(QIODevice::ReadOnly)) {
        a.setStyleSheet(file.readAll());
    }
    else {
        qDebug() << "load qss failed!";
    }

    ControllerCenter C;

    //MainWindow w;
    //w.show();


    return a.exec();
}
