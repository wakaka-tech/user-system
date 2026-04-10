#pragma once
#include<QNetworkRequest>
#include<QHttpServer>
#include<QHttpServerResponse>

#define  CONTROLLER_INIT(CLASS_NAME)\
public:\
	static std::shared_ptr<CLASS_NAME>createController()\
	{\
		return std::make_shared<CLASS_NAME>();\
    }
class ControllerApi {

	friend class Server;

public:
	virtual ~ControllerApi(){}

protected:
	virtual void registerRoute(QHttpServer* server) = 0;

private:

};