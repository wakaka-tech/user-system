#pragma once

#include <QObject>


#include"module/mainWindow/MainWindow.h"
#include"module/loginReg/LoginRegDlg.h"


class ControllerCenter  : public QObject
{
	Q_OBJECT

public:
	ControllerCenter(QObject *parent=nullptr);
	~ControllerCenter();


public:
	void slot_mainwindow_show();
	void slot_login_reg_show();

signals:


public:
	MainWindow* m_mainWindow;
	LoginRegDlg* m_loginRegDlg;

};

