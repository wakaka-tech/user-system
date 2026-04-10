#include "Server.h"



Server::Server(QObject *parent)
	: QObject(parent)
{}

Server::~Server()
{}


bool Server::start(const QHostAddress&address,qint16 port)
{
	if (!tcpServer.listen(QHostAddress(address), port))
	{
		qDebug() << "服务器开启失败";
		return false;
	}
	if (!httpServer.bind(&tcpServer))
	{
		qDebug() << "绑定失败";
		return false;
	}

	return true;
}

QString Server::address() 
{
	return tcpServer.serverAddress().toString();
}

quint16 Server::port() 
{
	return tcpServer.serverPort();
}

void Server::addController(std::shared_ptr<ControllerApi> controller)//智能指针
{

	controller->registerRoute(&httpServer);
	m_controller.emplace_back(controller);
}
