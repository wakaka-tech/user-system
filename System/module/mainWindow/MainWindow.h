#pragma once
#include<QObject>
#include <QWidget>
#include<QStandardItemModel>
#include<QMenu>


#include "ui_MainWindow.h"
#include"module/loginReg/LoginRegDlg.h"
#include"module/mainWindow/MainWindow.h"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; };
QT_END_NAMESPACE

class MainWindow : public QWidget
{
	Q_OBJECT

public:
	MainWindow(QWidget *parent = nullptr);
	~MainWindow();


	LoginRegDlg *login;

private:
	Ui::MainWindow *ui;

public:
	QStandardItemModel* m_model;
	QMenu* m_menu;
public:
	void initNavTreeView();
	void initAvater();


	void slot_QTreeView_clicked(const QModelIndex &index);
	void slot_tabCloseRequested_clicked(int index);
signals:
	void sig_go_login();
};

