#pragma once
#include<QTimer>
#include <QWidget>
#include "ui_Personal_center.h"
#include"common/network/enums.hpp"


QT_BEGIN_NAMESPACE
namespace Ui { class Personal_centerClass; };
QT_END_NAMESPACE

class Personal_center : public QWidget
{
	Q_OBJECT

public:
	Personal_center(QWidget *parent = nullptr);
	~Personal_center();
public slots:
	void on_baseData_clicked();
	void on_upDataPwd_clicked();
	void on_saveBtn_2_clicked();
	void on_saveBtn_clicked();

public:
	void slot_personal_center_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);
private:
	//消息提示
	QLabel* m_tipMsgLab{};
	QTimer* m_timer{};
	void setTipMsg(const QString& msg, int ms = 3000);

signals:
	void sig_getInfo();

private:
	Ui::Personal_centerClass *ui;
};

