#pragma once
#include<QHttpServer>
#include<QTcpServer>
#include<QList>

#include"controller/ControllerApi.hpp"

class Server  : public QObject
{
	Q_OBJECT

public:
	Server(QObject *parent=nullptr);
	~Server();

	bool start(const QHostAddress& address, qint16 port);

	QString address();
	quint16 port();

public:
	void addController(std::shared_ptr<ControllerApi>controller);

private:
	QList<std::shared_ptr<ControllerApi>> m_controller;


private:
	QHttpServer httpServer;
	QTcpServer tcpServer;


};

