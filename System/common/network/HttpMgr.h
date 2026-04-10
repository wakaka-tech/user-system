#pragma once
#include<QNetworkReply>
#include<QNetworkAccessManager>
#include<QHttpHeaders>

#include"common/josn/json.hpp"
#include"common/network/enums.hpp"
#include"common/Singleton.hpp"

class HttpMgr  : public QObject ,public Singleton<HttpMgr>
{
	Q_OBJECT
	friend class Singleton<HttpMgr>;
	HttpMgr(QObject* parent=nullptr);
public:

	~HttpMgr();
public:
	QNetworkAccessManager* m_manager;


	void post(const QUrl &url,ReqId req, Modules mod,const njson&json, ErrorCode errc);
	void put(const QUrl& url, ReqId req, Modules mod, const njson& json, ErrorCode errc, const QHttpHeaders& headers = {});
	void get(const QUrl& url, ReqId req, Modules mod, ErrorCode errc = ErrorCode::Success, const QHttpHeaders& headers = {}, const QVariantMap& params = {});
	void del(const QUrl& url, ReqId req, Modules mod, ErrorCode errc = ErrorCode::Success, const QHttpHeaders& headers={}, const QVariantMap& params = {});



signals:
	//发送http完成信号
	void sig_http_finished(ReqId reqId, Modules mod, const QString& msg, ErrorCode errc);
	//登录注册模块请求完成
	void sig_login_reg_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);
	//个人中心模块完成
	void sig_personal_center_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);

	void sig_userManager_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc);


public slots:
	void slot_http_finished(ReqId reqId, Modules mod, const QString& msg, ErrorCode errc);


};