#include "HttpMgr.h"
#include<QUrlQuery>
#include <QObject>


HttpMgr::HttpMgr(QObject *parent)
	: QObject(parent)
	,m_manager(new QNetworkAccessManager)
{
	//处理函数
	connect(this, &HttpMgr::sig_http_finished, this, &HttpMgr::slot_http_finished);


}

HttpMgr::~HttpMgr()
{}

void HttpMgr::post(const QUrl &url,ReqId req, Modules mod, const njson & json, ErrorCode errc)
{
	if (req == ReqId::login)
	{
		QNetworkRequest request(url);//
		request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");
		auto reply = m_manager->post(request, QByteArray::fromStdString(json.dump()));

		connect(reply, &QNetworkReply::finished, [=]
			{
				//读取服务器发送的信息
				auto data = reply->readAll();
				if (reply->error() != static_cast<QNetworkReply::NetworkError>(0)) {
					qDebug() << "post error:" << reply->error();
					emit sig_http_finished(ReqId::login, Modules::LoginReg, reply->url().toString(), ErrorCode::Error);
				}
				emit sig_http_finished(ReqId::login, Modules::LoginReg, data, ErrorCode::Success);
			});
    }else 
		if (req == ReqId::reg)
		{
			QNetworkRequest request(url);
			request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");
			auto reply = m_manager->post(request, QByteArray::fromStdString(json.dump()));

			connect(reply, &QNetworkReply::finished, [=]
				{
					//读取服务器发送的信息
					auto data = reply->readAll();
					if (reply->error() != static_cast<QNetworkReply::NetworkError>(0)) {
						qDebug() << "post error:" << reply->error();
						emit sig_http_finished(ReqId::reg, Modules::LoginReg, reply->url().toString(), ErrorCode::Error);
					}
					emit sig_http_finished(ReqId::reg, Modules::LoginReg, data, ErrorCode::Success);
				});
		}else 
		if (req == ReqId::user_add)
		{
			QNetworkRequest request(url);
			request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");
			auto reply = m_manager->post(request, QByteArray::fromStdString(json.dump()));

			connect(reply, &QNetworkReply::finished, [=]
				{
					//读取服务器发送的信息
					auto data = reply->readAll();
					if (reply->error() != static_cast<QNetworkReply::NetworkError>(0)) {
						qDebug() << "post error:" << reply->error();
						emit sig_http_finished(ReqId::reg, Modules::LoginReg, reply->url().toString(), ErrorCode::Error);
					}
					emit sig_http_finished(ReqId::reg, Modules::LoginReg, data, ErrorCode::Success);
				});
		}

}
void HttpMgr::put(const QUrl& url, ReqId req, Modules mod, const njson& json, ErrorCode errc, const QHttpHeaders& headers)
{
		QNetworkRequest request(url);
		request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");

		auto reply = m_manager->put(request, QByteArray::fromStdString(json.dump()));

		connect(reply, &QNetworkReply::finished, [=]
			{
				auto data = reply->readAll();
				if (reply->error() != QNetworkReply::NoError) {
					if (reply->error() == QNetworkReply::ContentNotFoundError) {
						qDebug() << "请求的资源未找到，服务器返回 404";
						// 可以在这里做更针对性的处理，比如提示用户检查 URL 等
					}
					else {
						qDebug() << "其他网络错误：" << reply->errorString();
					}
					emit sig_http_finished(req, mod, reply->url().toString(), ErrorCode::Error);
				}
				else {
					// 网络请求成功，进一步处理正常响应数据
					emit sig_http_finished(req, mod, data, ErrorCode::Success);
				}
			});
}

//void HttpMgr::get(const QUrl& url, ReqId req, Modules mod, ErrorCode errc, const QHttpHeaders& headers, const QVariantMap& params)
//{
//	QNetworkRequest request;
//	// 正确构建URL查询参数
//	if (!params.isEmpty()) {
//		QUrl _url = url;
//		QUrlQuery query;
//
//		// 在循环外创建QUrlQuery，添加所有参数
//		for (auto it = params.begin(); it != params.end(); ++it) {
//			query.addQueryItem(it.key(), it.value().toString());
//		}
//		_url.setQuery(query);
//		request.setUrl(_url);
//		qDebug() << "params is not null6666666666666666";
//	}
//	else {
//		// 如果没有参数，直接使用原始URL
//		request.setUrl(url);
//		qDebug() << "GET request without parameters";
//	}
//
//	// 设置请求头
//	request.setHeaders(headers);
//	// 发送请求
//	auto reply = m_manager->get(request);
//	// 连接响应处理函数
//	connect(reply, &QNetworkReply::finished, [=] {
//		// 读取服务器响应
//		auto data = reply->readAll();
//
//		if (reply->error() != QNetworkReply::NoError) {
//			qDebug() << "GET error:" << reply->errorString();
//			emit sig_http_finished(req, mod, reply->url().toString(), ErrorCode::Error);
//		}
//		else {
//			qDebug() << "toutoutoutotutou发送的Authorization头:" << headers.value("Authorization");
//			qDebug() << "toutoutoutotutou发送的Authorization头:" << headers.value("Authorization");
//			emit sig_http_finished(req, mod, data, ErrorCode::Success);
//		}
//
//		// 记得释放资源
//		reply->deleteLater();
//		});
//}
void HttpMgr::get(const QUrl& url, ReqId req, Modules mod, ErrorCode errc, const QHttpHeaders& headers, const QVariantMap& params)
{
	QNetworkRequest request;
	// 正确构建URL查询参数
	
		QUrl _url = url;
		QUrlQuery query;

		// 在循环外创建QUrlQuery，添加所有参数
		for (auto it = params.begin(); it != params.end(); ++it) {
			query.addQueryItem(it.key(), it.value().toString());
		}
		_url.setQuery(query);
		request.setUrl(_url);

	// 设置请求头
	request.setHeaders(headers);
	// 发送请求
	auto reply = m_manager->get(request);          //reply接受服务器信息
	// 连接响应处理函数
	connect(reply, &QNetworkReply::finished, [=] {
		// 读取服务器响应
		auto data = reply->readAll();

		if (reply->error() != QNetworkReply::NoError) {
			qDebug() << "GET error:" << reply->errorString();
			emit sig_http_finished(req, mod, reply->url().toString(), ErrorCode::Error);
		}
		else {
			emit sig_http_finished(req, mod, data, ErrorCode::Success);
		}

		// 记得释放资源
		reply->deleteLater();
		});
}
void HttpMgr::del(const QUrl& url, ReqId req, Modules mod, ErrorCode errc, const QHttpHeaders& headers, const QVariantMap& params)
{
	QNetworkRequest request;
	auto _url = url;
	if (!params.isEmpty())
	{
		for (auto it = params.begin(); it != params.end(); it++)
		{
			QUrlQuery query;
			query.addQueryItem(it.key(), it.value().toString());
			_url.setQuery(query);
		}
	}		
		request.setUrl(_url);

	request.setHeaders(headers);
	auto reply = m_manager->deleteResource(request);  //与其他不同的地方

	connect(reply, &QNetworkReply::finished, [=]
		{
			//读取服务器发送的信息
			auto data = reply->readAll();
			if (reply->error() != static_cast<QNetworkReply::NetworkError>(0)) {
				qDebug() << "get error:" << reply->error();
				//emit sig_http_finished(req, mod, reply->url().toString(), ErrorCode::Error);
				qDebug() << "删除失败";
			}
			//emit sig_http_finished(req, mod, data, ErrorCode::Success);
			qDebug() << "删除成功";
		});
}


void HttpMgr::slot_http_finished(ReqId reqId, Modules mod, const QString& msg, ErrorCode errc)
{
	switch (mod)
	{
	case Modules::LoginReg:
		emit sig_login_reg_mod_finished(reqId, msg, errc);
		break;
	case Modules::PersonalCenterPage:
		emit sig_personal_center_mod_finished(reqId, msg, errc);
		break;
	case Modules::UserMgr:
		emit sig_userManager_mod_finished(reqId, msg, errc);
		break;

	default:
		break;
	}
}