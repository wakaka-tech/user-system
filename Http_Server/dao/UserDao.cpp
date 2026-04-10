#include "UserDao.h"
#include"db.hpp"
#include"controller/LoginController.hpp"
#include<QSqlError>
#include<QCoreApplication>
#include<QSqlQuery>
#include"controller/UserController.hpp"

UserDao::UserDao()
	//:QObject(parent)
	//,userController(new UserController)
{

	//connect(userController, &UserController::upDataPwd, this, &UserDao::slot_upDataPwd);
}

UserDao::~UserDao()
{}

static std::shared_ptr<User> UserFrom(const QSqlQuery& query)
{
	auto user = std::make_shared<User>();
	user->user_id = query.value("user_id").toInt();
	user->username = query.value("username").toString();
	user->nick_name = query.value("nick_name").toString();
	user->password = query.value("password").toString();
	user->email = query.value("email").toString();
	user->phone_number = query.value("phone_number").toString();
	user->user_type = query.value("user_type").toString();
	user->is_active = query.value("is_active").toInt();
	user->register_time = query.value("register_time").toString();
	user->login_time = query.value("login_time").toString();
	return user;
}


//查找用户名
std::shared_ptr<User> UserDao::getUserByName(const QString & username, const QSqlDatabase& db)
{//查找缓存是否有
	auto it = m_Users.find(username);
	if (it != m_Users.end())
	{
		qDebug() << "在缓存中找到该用户";
		return it.value();
    }
	//查找数据库
	QSqlQuery query(db);

	query.prepare("SELECT * FROM users WHERE username=?");
	query.bindValue(0, username);

	if (!query.exec()) {
		qDebug() << "查询执行失败:" << query.lastError().text();
		return {};
	}
	if (!query.next())
	{
		qDebug() << "数据库没有找到该用户";
		return{};
	}
	//数据库找到用户，将用户信息存储到缓存m_Users
	auto user = UserFrom(query);

	qDebug() << "user_id value: " << query.value("user_id").toString();
	qDebug() << "username value: " << query.value("username").toString();
	qDebug() << "password value: " << query.value("password").toString();

	//将信息插入到缓存
	m_Users.insert(user->username, user);

	return user;
}


//查找昵称
std::shared_ptr<User> UserDao::getUserBynickName(const QString & nickname, const QSqlDatabase& db)
{//查找缓存是否有
	auto it = m_Users.find(nickname);
	if (it != m_Users.end())
	{
		qDebug() << "在缓存中找到该昵称";
		return it.value();
    }
	//查找数据库
	QSqlQuery query(db);

	query.prepare("SELECT * FROM users WHERE nick_name=?");
	query.bindValue(0, nickname);

	if (!query.exec()) {
		qDebug() << "查询执行失败:" << query.lastError().text();
		return {};
	}
	if (!query.next())
	{
		qDebug() << "数据库没有找到该昵称";
		return{};
	}
	//数据库找到用户，将用户信息存储到缓存m_Users
	auto user = UserFrom(query);


	//将信息插入到缓存
	m_Users.insert(user->nick_name, user);

	return user;
}


std::shared_ptr<User> UserDao::getUserByPhoneNumber(const QString & phoneNumber, const QSqlDatabase& db)
{//查找缓存是否有
	auto it = m_Users.find(phoneNumber);
	if (it != m_Users.end())
	{
		qDebug() << "在缓存中找到该用户";
		return it.value();
    }
	//查找数据库
	QSqlQuery query(db);

	query.prepare("SELECT * FROM users WHERE phone_number=?");
	query.bindValue(0, phoneNumber);

	if (!query.exec()) {
		qDebug() << "查询执行失败:" << query.lastError().text();
		return {};
	}
	if (!query.next())
	{
		qDebug() << "数据库没有找到手机号";
		return{};
	}
	//数据库找到用户，将用户信息存储到缓存m_Users
	auto user = UserFrom(query);

	//将信息插入到缓存
	m_Users.insert(user->phone_number, user);

	return user;
}



bool UserDao::createNewUser(std::shared_ptr<User> regUserInfo, const QSqlDatabase& db)
{
	QSqlQuery query(db);
	query.prepare("INSERT INTO users(username, nick_name, password) VALUES(?, ?, ?)");
	query.bindValue(0, regUserInfo->username);
	query.bindValue(1, regUserInfo->username);
	query.bindValue(2, regUserInfo->password);

	if (!query.exec())
	{
		qDebug() << "插入数据执行失败:" << query.lastError().text();
		qDebug() << "SQL 语句:" << query.lastQuery();
		return false;
	}

	// 对于 INSERT 语句，numRowsAffected() 在 SQLite 中可能返回 -1
	// 改用 lastInsertId() 检查是否插入成功
	bool success = !query.lastInsertId().isNull();
	qDebug() << "插入操作结果:" << (success ? "成功" : "失败");
	return success;
}


bool UserDao::insertUser(std::shared_ptr<User> addUserInfo, const QSqlDatabase& db)
{
	QStringList files;
	QStringList values;
	if (!addUserInfo->email.isEmpty())
	{
		files.append("email");
		values.append(QString("'%1'").arg(addUserInfo->email));
	}	
	if (!addUserInfo->phone_number.isEmpty())
	{
		files.append("phone_number");
		values.append(QString("'%1'").arg(addUserInfo->phone_number));
	}	
	if (!addUserInfo->user_type.isEmpty())
	{
		files.append("user_type");
		values.append(QString("'%1'").arg(addUserInfo->user_type));
	}

	QString sql = "INSERT INTO users(username,nick_name,password) VALUES(?,?,?)";
	if (!files.isEmpty()) {
		sql = QString("INSERT INTO users(username,nick_name,password, %1) VALUES(?,?,?, %2) ")
			.arg(files.join(","))
			.arg(values.join(","));
	}
	QSqlQuery query(db);
	query.prepare(sql);
	query.bindValue(0, addUserInfo->username);
	query.bindValue(1, addUserInfo->nick_name);
	query.bindValue(2, addUserInfo->password);


	if (!query.exec())
	{
		qDebug() << "插入数据执行失败:" << query.lastError().text();
		qDebug() << "SQL 语句:" << query.lastQuery();
		return false;
	}

	qDebug() << "插入数据执行成功:" << query.lastError().text();
	qDebug() << "SQL 语句:" << query.lastQuery();
	return true;
}

bool UserDao::slot_upDataPwd(const QString& newPwd, const QString& username, const QSqlDatabase& db)
{
	qDebug() << newPwd;
	QSqlQuery query(db);
	query.prepare("UPDATE users SET password = ? WHERE username = ?");
	query.bindValue(0, newPwd);
	query.bindValue(1, username);
	if (!query.exec()) {
		qDebug() << "更新密码失败:" << query.lastError().text();
	}
	
	return query.numRowsAffected() > 0;
}

bool UserDao::slot_upUserData(const QString& username, const QSqlDatabase& db)
{
	QSqlQuery query(db);
	auto username_Edit =UserController::userInfoMap.value("usernameEdit");
	auto phone_Edit = UserController::userInfoMap.value("phoneEdit");
	auto email_Edit = UserController::userInfoMap.value("emailEdit");
	//auto header =LoginController::userInfoMap.value("header");

	query.prepare("UPDATE users SET nick_name=?,email=?,phone_number=? WHERE username=?");
	query.bindValue(0, username_Edit);
	query.bindValue(1, email_Edit);
	query.bindValue(2, phone_Edit);
	query.bindValue(3, username);

	if (!query.exec())
	{
		return false;
	}
	return query.numRowsAffected() > 0;
}

bool UserDao::deleteUser(Object<User> user, const QSqlDatabase& db)
{
	QString sql = "DELETE FROM users WHERE TRUE %1";
	QStringList fields;
	if (!user->username.isEmpty()) {
		fields.append(QString(" AND username='%1' ").arg(user->username));
	}
	if (user->user_id > 0) {
		fields.append(QString(" AND user_id=%1 ").arg(user->user_id));
	}
	QSqlQuery query(db);
	sql = sql.arg(fields.join(""));
	if (!query.exec(sql))
	{
		return false;
	}
	return query.numRowsAffected() > 0;
}


//将所有数据库存储到users容器里面,不用任何查询参数与token认证                     //!!!!!!!!!!!
std::vector<Object<User>> UserDao::getUserInfo(std::shared_ptr<User> user, const QSqlDatabase& db)
{
	//判断穿入的user是否为空
	if (!user)
	{
		qDebug() << "传入的user为null";
		return {};
	}
	QSqlQuery query(db);

	ObjectList<User> users;        //创建储存Users的容器，存储数据库里面的用户信息
	QStringList queryList;

	queryList = { "SELECT * FROM users WHERE TRUE" };

	if (!user->username.isEmpty()) {
			
		queryList.append(QString(" AND username LIKE '%%1%'").arg(user->username));
		}
	if (!user->nick_name.isEmpty()) {
		queryList.append(QString(" AND nick_name LIKE '%%1%'").arg(user->nick_name));
	}
	if (!user->phone_number.isEmpty()) {
		queryList.append(QString(" AND phone_number LIKE '%%1%'").arg(user->phone_number));
	}
	if (!user->email.isEmpty()) {
		queryList.append(QString(" AND email ='%1'").arg(user->email));
	}
	if (user->is_active ==1) {
		queryList.append(QString(" AND is_active = %1").arg(user->is_active));
	}

	if (!query.exec(queryList.join("")))  //拼接字符串，并在数据库里面查询，若查询成功，返回该用户所有字段信息
	{
		qDebug() << "没有找到userlist";
	}
	else {
		qDebug() << "找到数据库userlist列表";
	}

	qDebug() << "查询失败！SQL:" << queryList.join("");
	qDebug() << "错误原因:" << query.lastError().text();  // 关键：获取数据库返回的错误
	//如果数据库里面有用户信息，则将数据库信息插入到Users容器里面储存
	while (query.next()) {            //获取查询到用户的所有信息,query存储了user的所有信息
		                              //query.exec   query.next必不可少
		users.emplace_back(UserFrom(query));
	}
	return users;        //返回users容器
}



//void UserDao::slot_upDataPwd(const QString& newPwd,const QString&username, const QSqlDatabase& db)
//{
//	qDebug() << newPwd;
//	QSqlQuery query(db);
//	query.prepare("UPDATE users SET password = ? WHERE username = ?");
//	query.bindValue(0, newPwd);
//	query.bindValue(1, username);
//	if (!query.exec()) {
//		qDebug() << "更新密码失败:" << query.lastError().text();
//	}
//
//}
