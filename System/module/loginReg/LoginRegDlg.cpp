#include "LoginRegDlg.h"
#include "common/core/SEventFilterObject.h"
#include"common/josn/json.hpp"
#include"common/network/HttpMgr.h"


#include <QPainter>
#include <QStaticText>
#include <QVBoxLayout>
#include <QSettings>

#include<QCoreApplication>

#include<QNetworkRequest>
#include<QNetworkAccessManager>
#include<QNetworkReply>

//构造函数
LoginRegDlg::LoginRegDlg(QWidget *parent)
    : QDialog(parent)
    , m_closeBtn (new QPushButton(this))
    , m_stackWidget(new QStackedWidget)
    , m_tipMsgLab(new QLabel(this))
    , m_timer(new QTimer(this))
{
    //固定窗口大小
    setFixedSize(740, 470);
    //去掉边框
    setWindowFlag(Qt::FramelessWindowHint);
    //设置窗口背景透明
    setAttribute(Qt::WA_TranslucentBackground);
    //设置过滤器
    installEventFilter(new SEventFilterObject(this));

    //右边的矩形
	m_rightRect = { 9,40,width() - 18,height() - 40 * 2 };
    //左边得矩形
	m_leftRect = { 9,9,185,height() - 18 };
    //弦矩形
	m_midRect = { 9,9,370,height() - 18 };

    //调整关闭按钮位置
    m_closeBtn->setObjectName("closeBtn");
	m_closeBtn->move(width() - 45, 45);
    m_closeBtn->setFixedSize(32, 32);
    //当点击按钮时，关闭窗口
    connect(m_closeBtn, &QPushButton::clicked, this, &LoginRegDlg::close);

    //美化一下按钮(Qt 样式表)
#if 0
    setStyleSheet(R"(#closeBtn{image:url(':/Resource/close.png');border:none;}
                     #closeBtn:hover{image:url(':/Resource/close-hover.png');}
QLineEdit{ border:none; border-bottom:1px solid rgb(223,223,223); height:30px;font:normal 12pt '微软雅黑';
height:30px;}
QLineEdit:hover{border-bottom:1px solid #1b2d43;}
#goRegBtn{border:none;color:#a6a6a6;}
#goRegBtn:hover{color:#838383;}
QCheckBox{color:#a6a6a6;}
QCheckBox:hover{color:#838383;}
QCheckBox::indicator{image:url(':/Resource/uncheck.png');width:16px;height:16px;}
QCheckBox::indicator:checked{image:url(':/Resource/check.png')}
#loginBtn{background-color:#2b3d52;color:white;font-size:10pt;border-radius:5px;}
#loginBtn:hover{background-color:#6385ad;}
#regBtn{
    background-color:#ed474c;color:white;
    border-top-left-radius:15px;
    height:35px;
}
#regBtn:hover{font-size:15pt;}
#goLoginBtn{
    background-color:#2b3d52;color:white;
    border-bottom-right-radius:15px;
    height:35px;
}
#goLoginBtn:hover{background-color:#6385ad;}
/*#regW{background-color:#e6e7e8;}*/
)");
#endif 

    auto loginW = CreateLoginWidget();
    //loginW->setParent(this);
    //loginW->move(415,162);
    //loginW->hide();

    auto regW = CreateRegWidget();
    //regW->setParent(this);
    //regW->move(415,162);
    //regW->show();

#if 0
    connect(m_goLoginBtn, &QPushButton::clicked, this, [=] {
            regW->hide();
            loginW->show();
        });
    connect(m_goRegBtn, &QPushButton::clicked, this, [=] {
            regW->show();
            loginW->hide();
        });
#else
    m_stackWidget->addWidget(loginW);   //0
    m_stackWidget->addWidget(regW);     //1

    m_stackWidget->setParent(this);
    m_stackWidget->move(415,162);
    m_stackWidget->resize(250,220);
    m_stackWidget->show();

    connect(m_goLoginBtn, &QPushButton::clicked, this, [=] {
        //m_stackWidget->setCurrentIndex(0);
        m_stackWidget->setCurrentWidget(loginW);
        });
    connect(m_goRegBtn, &QPushButton::clicked, this, [=] {
        //m_stackWidget->setCurrentIndex(1);
        m_stackWidget->setCurrentWidget(regW);
        });
#endif

    m_tipMsgLab->move(418, 376);
    m_tipMsgLab->setAlignment(Qt::AlignCenter);
    m_tipMsgLab->setFixedWidth(250);
    m_timer->callOnTimeout(m_tipMsgLab, &QLabel::clear);


    QSettings settings("config.ini", QSettings::Format::IniFormat);
    m_autoLoginChx->setChecked(settings.value("user/auto_login").toBool());
    m_rememberPwdChx->setChecked(settings.value("user/remember_pwd").toBool());
    m_usernameEdit->setText(settings.value("user/username").toString());
    m_passwordEdit->setText(settings.value("user/password").toString());

    //连接信号与槽
    connect(HttpMgr::instance().get(), &HttpMgr::sig_login_reg_mod_finished, this, &LoginRegDlg::slot_login_reg_mod_finished);

    //自动点击登录
  /*  if (m_autoLoginChx->isChecked())
    {
        m_loginBtn->clicked();
    }*/

}
//析构函数
LoginRegDlg::~LoginRegDlg()
{}

void LoginRegDlg::paintEvent(QPaintEvent * ev)
{
    QPainter painter(this);
    //设置抗锯齿
    painter.setRenderHint(QPainter::RenderHint::Antialiasing);

    //右边的矩形
	painter.fillRect(m_rightRect, Qt::white);

    //渐变色
    QGradient grad(QGradient::NightFade);
    painter.setBrush(grad);
    painter.setPen(Qt::NoPen);

    //绘制左边矩形
    painter.fillRect(m_leftRect, grad);

    //绘制弦
    painter.drawChord(m_midRect, -90 * 16, 180 * 16);

    //绘制文本
    //1,欢迎
    painter.setPen(Qt::white);
    painter.setFont(QFont("微软雅黑",30));
    painter.drawText(48 - 8, 80, "用户管理系统");
    //2,版权声明
    painter.setFont(QFont("微软雅黑",10));
    painter.drawStaticText(48, 120, QStaticText("登录注册界面--哇咔咔"));
    //绘制图片
    painter.drawPixmap(QRect(40, 200, 250, 250), QPixmap(":/Resource/cai.png"));
    painter.drawPixmap(QRect(40, 200, 250, 250), QPixmap(":/Resource/dream.png"));
    //绘制logo
    painter.drawPixmap(QPoint(400, 70), QPixmap(":/Resource/definition.png"));

}

void LoginRegDlg::slot_login()
{
    auto username = m_usernameEdit->text().trimmed();
    auto password = m_passwordEdit->text().trimmed();

    if (username.isEmpty()) {
        qDebug() << "用户名不能为空";
        setTipMsg("用户名不能为空");
        return;
    }
    if (password.isEmpty()) {
        qDebug() << "密码不能为空";
        setTipMsg("密码不能为空");
        return;
    }
	setTipMsg("登录中...",99999999);
    qDebug() << "登录中...";


     njson body = {
 {"username",username},
 {"password",password},
 };
    //发送登录请求
     //QNetworkAccessManager *manager=new QNetworkAccessManager(this);
     HttpMgr::instance()->post(QUrl("http://127.0.0.1:8848/login"), ReqId::login, Modules::LoginReg, body, ErrorCode::Success);

   // //创建网络对象
   // QNetworkAccessManager* manager = new QNetworkAccessManager(this);
   // QNetworkRequest request(const QUrl("http://127.0.0.1:8848/login"));
   // request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");
   // njson body = {
   // {"username",username},
   // {"password",password},
   // };
   // //发出请求
   //auto reply= manager->post(request, QByteArray::fromStdString(body.dump()));
   //connect(reply, &QNetworkReply::finished, [=]()
   //    { //判断是否有错误
   //        if (reply->error() == QNetworkReply::NoError) {
   //            //接受数据
   //            auto data = reply->readAll();
   //            qDebug() << QString::fromUtf8(data);
   //            //解析json
   //            auto json = njson::parse(data);
   //            setTipMsg(json["message"].get<QString>());
   //        }
   //        manager->deleteLater();
   //        reply->deleteLater();
   //    });
    //登录成功保存账号和密码
    QSettings settings("config.ini", QSettings::Format::IniFormat);
	settings.setValue("user/auto_login", m_autoLoginChx->isChecked());
	settings.setValue("user/remember_pwd", m_rememberPwdChx->isChecked());
    settings.setValue("user/username", username);
    if (m_rememberPwdChx->isChecked()) {
		settings.setValue("user/password", password);
    }
    else {
		settings.setValue("user/password", "");
    }
}

void LoginRegDlg::slot_reg()
{
    auto username = m_reg_usernameEdit->text().trimmed();
    auto password = m_reg_passwordEdit->text().trimmed();
    auto confirmPassword = m_reg_confirmPasswordEdit->text().trimmed();

    if (username.isEmpty()) {
        qDebug() << "用户名不能为空";
        setTipMsg("用户名不能为空");
        return;
    }
    if (password.isEmpty()) {
        qDebug() << "密码不能为空";
        setTipMsg("密码不能为空");
        return;
    }
    if (confirmPassword.isEmpty()) {
        qDebug() << "确认密码不能为空";
        setTipMsg("确认密码不能为空");
        return;
    }
    if (password != confirmPassword) {
        setTipMsg("两次密码输入不一致");
        return;
    }

	setTipMsg("注册中...",99999999);
    qDebug() << "注册中...";

    //发送登录请求
    njson body = {
        {"nick_name","temp"},
        {"username",username},
        {"password",password},
    };
    
    HttpMgr::instance()->post(QUrl("http://127.0.0.1:8848/reg"), ReqId::reg, Modules::LoginReg, body, ErrorCode::Success);

}

QWidget* LoginRegDlg::CreateLoginWidget()
{
    auto w = new QWidget;
    //w->setStyleSheet("background-color:#e6e7e8;");
    m_usernameEdit = new QLineEdit;
    m_usernameEdit->setPlaceholderText("用户名");

    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setPlaceholderText("密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);

    m_autoLoginChx = new QCheckBox("自动登录");

    m_rememberPwdChx= new QCheckBox("记住密码");

	m_goRegBtn = new QPushButton("注册账号");
	m_goRegBtn->setObjectName("goRegBtn");

	m_loginBtn = new QPushButton("登  录");
    m_loginBtn->setObjectName("loginBtn");
    m_loginBtn->setFixedHeight(40);


    connect(m_loginBtn, &QPushButton::clicked, this, &LoginRegDlg::slot_login);
    //取消记住密码，自动取消自动登录
    connect(m_rememberPwdChx, &QCheckBox::checkStateChanged, [this](Qt::CheckState state)
        {
            if (state != Qt::Checked) {
				m_autoLoginChx->setChecked(false);
            }
        });

    //布局管理器来管理所有控件
    //1,垂直布局管理器，让控件自动垂直对齐
    auto vlayout = new QVBoxLayout;
    vlayout->setContentsMargins(0, 0, 0, 0);
    vlayout->addWidget(m_usernameEdit);
    vlayout->addWidget(m_passwordEdit);
    //加个弹簧
    //vlayout->addStretch();
    //修改布局间距
    vlayout->setSpacing(15);

    //2,水平布局管理器，让控件自动水平排列
    auto hlayout = new QHBoxLayout;
    hlayout->setContentsMargins(0, 10, 0, 10);
    hlayout->addWidget(m_autoLoginChx);
    hlayout->addWidget(m_rememberPwdChx);
    hlayout->addWidget(m_goRegBtn);

    //4,外层垂直布局管理器
    auto mlayout = new QVBoxLayout;
    mlayout->setContentsMargins(0, 0, 0, 0);
    mlayout->setSpacing(12);
    mlayout->addLayout(vlayout);
    mlayout->addLayout(hlayout);
    mlayout->addWidget(m_loginBtn);
    mlayout->addStretch();

    //把布局交给w
    w->setLayout(mlayout);
    return w;
}

QWidget* LoginRegDlg::CreateRegWidget()
{
    auto w = new QWidget;
    w->setObjectName("regW");
    //w->setStyleSheet("background-color:#e6e7e8;");

    m_reg_usernameEdit = new QLineEdit;
    m_reg_usernameEdit->setPlaceholderText("请输入账号");

    m_reg_passwordEdit = new QLineEdit;
    m_reg_passwordEdit->setPlaceholderText("请输入密码");
    m_reg_passwordEdit->setEchoMode(QLineEdit::Password);

    m_reg_confirmPasswordEdit = new QLineEdit;
    m_reg_confirmPasswordEdit->setPlaceholderText("请输入确认密码");
    m_reg_confirmPasswordEdit->setEchoMode(QLineEdit::Password);

	m_regBtn = new QPushButton("注  册");
    m_regBtn->setObjectName("regBtn");

    m_goLoginBtn = new QPushButton("返回登录");
    m_goLoginBtn->setObjectName("goLoginBtn");

    connect(m_regBtn, &QPushButton::clicked, this, &LoginRegDlg::slot_reg);

    //1,垂直布局
    auto vlayout = new QVBoxLayout;
    vlayout->addWidget(m_reg_usernameEdit);
    vlayout->addWidget(m_reg_passwordEdit);
    vlayout->addWidget(m_reg_confirmPasswordEdit);
    vlayout->setSpacing(15);

    //2,水平布局
    auto hlayout = new QHBoxLayout;
    hlayout->setContentsMargins(0, 9, 0, 9);
    hlayout->setSpacing(0);
    hlayout->addWidget(m_regBtn);
    hlayout->addWidget(m_goLoginBtn);

    //3,主布局
    auto mlayout = new QVBoxLayout;
    mlayout->addLayout(vlayout);
    mlayout->addLayout(hlayout);
    vlayout->setSpacing(12);

    w->setLayout(mlayout);
    return w;
}

void LoginRegDlg::setTipMsg(const QString& msg,int ms)
{
	m_tipMsgLab->setText(QString("<font color='red'>%1</font>").arg(msg));
    m_timer->start(ms);
}

void LoginRegDlg::slot_login_reg_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc)
{
    if (errc != ErrorCode::Success) {

        setTipMsg(msg);
        return;
    }

        auto json = njson::parse(msg.toUtf8());
        //setTipMsg(json["message"].get<QString>());        //返回服务器里面的名为“message”的键名
        if (reqId == ReqId::login) {
            //获取token 
            try
            {
                //解析出token,若json出问题，则为空，密码错误
                auto token = json["data"]["token"].get<QString>();
            }
            catch (const std::exception&)
            {
                setTipMsg("密码不正确,亲确认密码后重新输入");
                return;
            }
            //若没有问题，解析出token
            auto token = json["data"]["token"].get<QString>();
           qDebug() << "客户端解析服务器的token" << token;
           //保存token
           qApp->setProperty("token", token);
           qDebug() << "登陆成功 success";
           emit sig_login_finished();
        }
        else if (reqId == ReqId::reg) {
            qDebug() << "注册成功 success";
            setTipMsg(json["message"].get<QString>());
        }

}

