#pragma once
#include<QStandardItemModel>
#include <QWidget>
#include "ui_userManagerPage.h"
#include"common/network/enums.hpp"

//#include"module/mainWindow/ControllerCenter.h"


QT_BEGIN_NAMESPACE
namespace Ui { class userManagerPageClass; };
QT_END_NAMESPACE

class userManagerPage : public QWidget
{
	Q_OBJECT

public:
	userManagerPage(QWidget *parent = nullptr);
	~userManagerPage();

	QStandardItemModel* model;

public slots:
	void on_delBtn_clicked();
public:
	void slot_userManager_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);
public slots:

	void on_searchBtn_clicked();
	void on_addBtn_clicked();
private:
	Ui::userManagerPageClass *ui;

protected:

};

