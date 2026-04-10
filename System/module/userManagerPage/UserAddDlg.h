#pragma once
#include<QTimer>
#include <QWidget>
#include "ui_UserAddDlg.h"

QT_BEGIN_NAMESPACE
namespace Ui { class UserAddDlgClass; };
QT_END_NAMESPACE

class UserAddDlg : public QWidget
{
	Q_OBJECT

public:
	UserAddDlg(QWidget *parent = nullptr);
	~UserAddDlg();
	//void setTipMsg( QString& msg, int ms=3000);
	QTimer* m_timer;

public slots:
	void on_okBtn_clicked();
private:
	Ui::UserAddDlgClass *ui;
signals:
	void successful( QString& msg,int ms=2000);
};
