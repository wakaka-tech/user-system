#include<QCoreApplication>
#include<QHttpServer>

#include"Server.h"
#include"controller/LoginController.hpp"
#include"controller/UserController.hpp"


int main(int argc, char* argv[]) 
{
	QCoreApplication a(argc, argv);

	//控制器添加Login模块
	Server server;
	server.addController(LoginController::createController());
	server.addController(UserController::createController());

	if (!server.start(QHostAddress("127.0.0.1"), 8848))
	{
		qDebug() << "服务器开启失败";
	}
	qDebug() << "服务器地址：" << server.address() << "服务器端口号：" << server.port();

	return a.exec();
}