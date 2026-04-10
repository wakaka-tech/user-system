#include "UserAddDlg.h"
#include "common/josn/json.hpp"
#include"common/network/HttpMgr.h"
//#include"userManagerPage.h"



UserAddDlg::UserAddDlg(QWidget *parent)
	: QWidget(parent)
	,m_timer(new QTimer(this))
	, ui(new Ui::UserAddDlgClass())
{
	ui->setupUi(this);


	connect(this, &UserAddDlg::successful, this, [=](QString &msg,int ms)
		{
			ui->m_tipMsgLab->setText(QString("%1").arg(msg));
			
			m_timer->start(ms);
		});

	connect(m_timer, &QTimer::timeout, ui->m_tipMsgLab, &QLineEdit::clear);
}

UserAddDlg::~UserAddDlg()
{
	delete ui;
}

void UserAddDlg::on_okBtn_clicked()
{
	auto phoneNumber = ui->phoneEdit->text().trimmed();
	auto nickName = ui->nickNameEdit->text().trimmed();
	auto password = ui->pwdEdit->text().trimmed();
	auto userName = ui->usernameEdit->text().trimmed();
	auto email = ui->emailEdit->text().trimmed();
	auto userType = ui->userTypeEdit->text().trimmed();

	njson body = {
		{"username",userName},
		{"nick_name",nickName},
		{"phone_number",phoneNumber},
		{"password",password},
		{"user_type",userType},
		{"email",email}
	};


	HttpMgr::instance()->post(QUrl("http://127.0.0.1:8848/addUser"),
		ReqId::user_add,
		Modules::UserMgr,
		body,
		ErrorCode::Success);

	qDebug() << __FUNCDNAME__;
    qDebug() << "Clicked addbtn";

	QString msg = "插入用户成功";
	emit successful(msg);
}


//void UserAddDlg::setTipMsg( QString& msg, int ms)
//{
//	ui->m_tipMsgLab->setText(QString("<font color='red'>%1</font>").arg(msg));
//	m_timer->start(ms);
//}	