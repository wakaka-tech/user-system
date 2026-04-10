#include "Personal_center.h"
#include<QFile>
#include"common/network/HttpMgr.h"
#include<QJsonDocument>
#include<QJsonObject>
#include<QMessageBox>
#include<QApplication>
#include<QLabel>
#include <QVariantMap>
Personal_center::Personal_center(QWidget *parent)
	: QWidget(parent)
	, ui(new Ui::Personal_centerClass())
{
	ui->setupUi(this);

	//给按钮起别名
	ui->saveBtn->setObjectName("saveBtn1");
	ui->saveBtn_2->setObjectName("saveBtn1");
	ui->closeBtn->setObjectName("closeBtn2");
	ui->closeBtn_2->setObjectName("closeBtn2");


#if 0
	//QString token = qApp->property("token").toString();
	//qDebug() << "原始 Token:" << token;  // 输出: "{f6f0af90-142b-4b1c-bd64-94aa18ff5a50}"
	//// 移除花括号
	//QString cleanToken = token.remove('{').remove('}');
	//qDebug() << "处理后的 Token:" << cleanToken;  // 输出: "f6f0af90-142b-4b1c-bd64-94aa18ff5a50"

	//// 创建请求头并添加处理后的 Token
	//QHttpHeaders headers;
	//headers.append(QHttpHeaders::WellKnownHeader::Authorization,
	//	"Bearer " + cleanToken.toUtf8());  // 使用 cleanToken

	//// 发送请求
	//HttpMgr::instance()->get(
	//	QUrl("http://127.0.0.1:8848/getInfo"),
	//	ReqId::Get_info,
	//	Modules::PersonalCenterPage,
	//	ErrorCode::Success,
	//	headers,
	//	{}
	//);

#endif // !1


    QString token = qApp->property("token").toString();
    // 创建请求头并添加 Authorization

	//QVariantMap params;
	//params["user_id"] = "11";
	//params["username"] = "haha";


    QHttpHeaders headers;
    headers.append(QHttpHeaders::WellKnownHeader::Authorization,token.toUtf8());  
    // 发送请求（示例）
    HttpMgr::instance()->get(
        QUrl("http://127.0.0.1:8848/getInfo"),
        ReqId::Get_info,
        Modules::PersonalCenterPage,
        ErrorCode::Success,
        headers,  // 传递包含 Token 的请求头
		{}
    );

	///HttpMgr::instance()->get(QUrl("http://127.0.0.1:8848/getInfo"), ReqId::Get_info, Modules::PersonalCenterPage);
	connect(HttpMgr::instance().get(), &HttpMgr::sig_personal_center_mod_finished, this, &Personal_center::slot_personal_center_mod_finished);

}

Personal_center::~Personal_center()
{
	delete ui;
}

//点击更换页面
void Personal_center::on_baseData_clicked()
{
	ui->stackedWidget->setCurrentWidget(ui->baseDataPage);
}
void Personal_center::on_upDataPwd_clicked()
{
	ui->stackedWidget->setCurrentWidget(ui->upDataPwdPage);
}

void Personal_center::on_saveBtn_2_clicked()
{

	auto oldPwd = ui->old_Pwd_Edit->text().trimmed();
	auto newPwd = ui->new_Pwd_Edit->text().trimmed();
	auto confirmPwd = ui->confirm_Pwd_Edit->text().trimmed();
	auto user_id = qApp->property("user_id");

	QString token = qApp->property("token").toString();
	// 创建请求头并添加 Authorization
	qDebug() << "重置密码头重置密码头：" << token ;
	try
	{
		QHttpHeaders headers;
		headers.append(QHttpHeaders::WellKnownHeader::Authorization, token.toUtf8());
		// 发送请求（示例）
		njson body = {
			//{"userId",user_id},
			{"oldPwd",oldPwd},
			{"newPwd",newPwd},
			{"confirmPwd",confirmPwd},
			{"header",token}
		};
		HttpMgr::instance()->put(QUrl("http://127.0.0.1:8848/resetPwd"),
			ReqId::reset_pwd,
			Modules::PersonalCenterPage,
			body, 
			ErrorCode::Success,
			headers
		);
	}
	catch (const std::exception&e)
	{
		qDebug() << "出错，发送接口失败";
		qDebug() << e.what();
	}
}

void Personal_center::on_saveBtn_clicked()
{
	auto nameEdit = ui->usernameEdit->text().trimmed();
	auto phoneEdit = ui->phoneEdit->text().trimmed();
	auto emailEdit = ui->emailEdit->text().trimmed();

	QString token = qApp->property("token").toString();
	// 创建请求头并添加 Authorization
	qDebug() << "重置密码头重置密码头：" << token;
	try
	{
		QHttpHeaders headers;
		headers.append(QHttpHeaders::WellKnownHeader::Authorization, token.toUtf8());
		// 发送请求（示例）
		njson body = {
			{"usernameEdit",nameEdit},
			{"phoneEdit",phoneEdit},
			{"emailEdit",emailEdit},
			{"header",token}
		};
		HttpMgr::instance()->put(QUrl("http://127.0.0.1:8848/resetInfo"),
			ReqId::reset_pwd,
			Modules::PersonalCenterPage,
			body,
			ErrorCode::Success,
			headers
		);
	}
	catch (const std::exception& e)
	{
		qDebug() << "出错，发送接口失败";
		qDebug() << e.what();
	}

}

//消息提示
void Personal_center::setTipMsg(const QString& msg, int ms)
{
    m_tipMsgLab->setText(QString("<font color='red'>%1</font>").arg(msg));   //显示在登录下方
    m_timer->start(ms);       //定时器
}

void Personal_center::slot_personal_center_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc)
{
	if (errc != ErrorCode::Success)
	{
		qDebug() << "personal_center_mod_finished  getInfo 有误";
		return;
	}
	try
	{
		if (reqId == ReqId::Get_info)
		{
			//auto json = njson::parse(msg.toStdString());
			auto json = njson::parse(msg.toUtf8());
			std::cout << json.dump(3);
	
			//获取数据
			auto& data = json["data"];
			//qDebug() <<data["user_id"].dump();
			qApp->setProperty("user_id", QVariant::fromValue(data["user_id"]));//保存user_id

			ui->nicknameVLab->setText(data["username"]);
			ui->phoneVLab->setText(data["phone_number"]);
			ui->emailVLab->setText(data["email"]);

			//将时间变正常login_time
			auto dt = QDateTime::fromString(data["register_time"], Qt::DateFormat::ISODate);
			ui->regTimeVLab->setText(dt.toString("yyyy-MM-dd hh-mm-ss"));

			auto login_time = QDateTime::fromString(data["login_time"], Qt::DateFormat::ISODate);
			ui->loginTimeVLab->setText(login_time.toString("yyyy-MM-dd hh-mm-ss"));

			ui->usernameEdit->setText(data["nick_name"]);
			ui->phoneEdit->setText(data["phone_number"]);
			ui->emailEdit->setText(data["email"]);
			//ui->manRbtn->setChecked(data["sex"] == 1);
			//ui->womanRBtn->setChecked(data["sex"] == 0);
		}
		else if (reqId == ReqId::reset_pwd)
		{

		}
	}
	catch (const std::exception& e)
	{
		qDebug() << e.what();
	}

	//		auto json = njson::parse(QByteArray::fromStdString(msg.toStdString()));
}

