#pragma once

/**
 * ErrorCode.
 */
enum class ErrorCode
{
	Success,
	Error,
	NetworkError
};

/**
 * 模块.
 */
enum class Modules 
{
	LoginReg,		          /*登录注册模块*/
	PersonalCenterPage,       /*个人中心模块*/

	UserMgr,                  /*用户管理模块*/
};

/**
 * 请求ID.
 */
enum class ReqId
{
	/** 登录注册模块的请求 */
	login,
	reg,
	
	Get_info,
	reset_pwd,

	/*用户列表请求*/
	user_list,
	user_add,

	del_user
};
