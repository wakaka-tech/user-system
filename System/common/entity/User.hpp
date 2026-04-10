#pragma once

#include"common/josn/json.hpp"
/**
 * 用户实体.
 */
struct User {
	qint64 user_id;		/*!用户ID*/
	QString username;	/*!用户名*/
	QString nick_name;	/*!昵称*/
	QString password;	/*!密码*/
	QString email;		/*!邮箱*/
	QString phone_number;	/*!手机号*/
	QString user_type;		/*!用户类型*/
	QString avatar;			/*!用户头像*/
	quint8 sex;				/*!用户性别*/
	quint8 is_active;		/*!用户状态TREU(正常) FALSE(禁用) */
	QString register_time;	/*!注册时间*/
	QString login_time;		/*!最后登录时间*/
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT_HDY(User,
	user_id,username,nick_name,password,email,phone_number,user_type,avatar,is_active,sex,
	register_time,login_time)