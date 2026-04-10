#pragma once

#include<QSqlDatabase>


class SqlUtils
{
public:
	static QSqlDatabase getDatabase(const QString& conName = "hdy_default_con")
	{
		//根据连接名获取连接,查看是否打开链接
		auto db = QSqlDatabase::database(conName);
		if (db.isOpen() && db.isValid()) {
			return db;
		}

		//打开连接
		db = QSqlDatabase::addDatabase("QMYSQL", conName);
		db.setDatabaseName("manager_system");
		db.setHostName("localhost");
		db.setPort(3306);
		db.setUserName("root");
		db.setPassword("123456");

		if (!db.open()) {
			qWarning() << "数据库连接失败" ;
			return {};
		}
		qWarning() << "数据库连接成功";
		return db;
	}
};
