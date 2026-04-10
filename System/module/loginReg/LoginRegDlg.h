#pragma once

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include <QStackedWidget>
#include <QLabel>
#include <QTimer>

#include"common/network/enums.hpp"


class LoginRegDlg : public QDialog
{
    Q_OBJECT

public:
    LoginRegDlg(QWidget *parent = nullptr);
    ~LoginRegDlg();

protected:
    void paintEvent(QPaintEvent*ev)override;
public slots:
    void slot_login();
    void slot_reg();
private:
    QRect m_rightRect;
    QRect m_leftRect;
    QRect m_midRect;

    QPushButton* m_closeBtn{};
    //登录界面
    QLineEdit* m_usernameEdit{};
    QLineEdit* m_passwordEdit{};
    QCheckBox* m_autoLoginChx{};
    QCheckBox* m_rememberPwdChx{};
    QPushButton* m_goRegBtn{};
    QPushButton* m_loginBtn{};
    QWidget* CreateLoginWidget();

    //注册界面
    QLineEdit* m_reg_usernameEdit{};
    QLineEdit* m_reg_passwordEdit{};
    QLineEdit* m_reg_confirmPasswordEdit{};
    QPushButton* m_regBtn{};
    QPushButton* m_goLoginBtn{};
    QWidget* CreateRegWidget();

    //StackedWidget
    QStackedWidget* m_stackWidget{};

    //消息提示
    QLabel* m_tipMsgLab{};
    QTimer* m_timer{};
    void setTipMsg(const QString& msg,int ms = 3000);

signals:
        void sig_login_finished();
public:
    void slot_login_reg_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);

};
