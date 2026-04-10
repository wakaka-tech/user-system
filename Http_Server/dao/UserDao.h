#pragma once
#include<QMap>
#include<QHttpServerRequest>
#include"entity/User.hpp"
#include"db.hpp"




class UserDao
{

public:
	UserDao();
	~UserDao();
	//UserController* userController;


	std::shared_ptr<User>getUserByName(const QString& username,const QSqlDatabase&db=SqlUtils::getDatabase());
	std::shared_ptr<User> getUserBynickName(const QString& nickname, const QSqlDatabase& db = SqlUtils::getDatabase());
	std::shared_ptr<User> getUserByPhoneNumber(const QString& phoneNumber, const QSqlDatabase& db = SqlUtils::getDatabase());



	bool createNewUser(std::shared_ptr<User>regUserInfo,const QSqlDatabase&db=SqlUtils::getDatabase());
	bool insertUser(std::shared_ptr<User> addUserInfo, const QSqlDatabase& db = SqlUtils::getDatabase());
	bool deleteUser(Object<User> user, const QSqlDatabase& db = SqlUtils::getDatabase());


	QMap<QString, std::shared_ptr<User>>m_Users;

	bool slot_upDataPwd(const QString& newPwd, const QString& username, const QSqlDatabase& db = SqlUtils::getDatabase());

	bool slot_upUserData(const QString& username, const QSqlDatabase& db = SqlUtils::getDatabase());




	std::vector<Object<User>> getUserInfo(std::shared_ptr<User> user,const QSqlDatabase& db = SqlUtils::getDatabase());


};

