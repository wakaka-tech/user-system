#include "ControllerCenter.h"

ControllerCenter::ControllerCenter(QObject *parent)
	: QObject(parent)
	, m_mainWindow(nullptr)
	, m_loginRegDlg(new LoginRegDlg)
{
	m_loginRegDlg->show();
	connect(m_loginRegDlg, &LoginRegDlg::sig_login_finished, this, &ControllerCenter::slot_mainwindow_show);

}

ControllerCenter::~ControllerCenter()
{}


void ControllerCenter::slot_mainwindow_show()
{
	m_loginRegDlg->hide();
	m_loginRegDlg->deleteLater();
	m_loginRegDlg = nullptr;

	if (!m_mainWindow)
	{
		m_mainWindow = new MainWindow;
		connect(m_mainWindow, &MainWindow::sig_go_login, this, &ControllerCenter::slot_login_reg_show);
	}
	m_mainWindow->show();

}

void ControllerCenter::slot_login_reg_show()
{
	m_mainWindow->hide();
	m_mainWindow->deleteLater();
	m_mainWindow = nullptr;
	if (!m_loginRegDlg)
	{

		m_loginRegDlg = new LoginRegDlg;

		connect(m_loginRegDlg, &LoginRegDlg::sig_login_finished, this, &ControllerCenter::slot_mainwindow_show);
	}
	m_loginRegDlg->show();
}