#pragma once
#include"controller/ControllerApi.hpp"
#include"base/json-hdy/json.hpp"
#include"base/Result.hpp"
#include"LoginController.hpp"
#include"dao/db.hpp"
#include"dao/UserDao.h"


class UserController :public ControllerApi
{
    //Q_OBJECT
    CONTROLLER_INIT(UserController)



public:
    UserDao m_userdao;
    inline static QMap<QString, QString> userInfoMap;               //!!!!!!重点，必看


signals:
    //void upDataPwd(const QString&newPwd);
public:
    auto resetPwd(const QHttpServerRequest& req)
    {
        auto json = njson::parse(req.body().toStdString());
        //auto& id = json["user_id"];

        QString oldPwd = json["oldPwd"];
        QString newPwd = json["newPwd"];
        QString confirmPwd = json["confirmPwd"];
        QString header = json["header"];
        // quint32 userId = json["user_id"];


         //获取token
        auto& headers = req.headers();
        QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！

        qDebug() << "重置密码获取的token：" << header;

        //查找头ken，返回迭代器，通过it.value访问user。在查找user
        auto it = LoginController::m_caches.find(header);
        // 增加迭代器有效性判断
        if (it == LoginController::m_caches.end()) {
            qDebug() << "没有找到了客户端发来的token" << token;
            // 处理没找到的情况，比如返回错误响应
            return QHttpServerResponse("application/json",
                QByteArray::fromStdString(
                    Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
                ));
        }
        else
        {
            qDebug() << "找到了重置密码客户端发来的token" << header;
        }
        auto user = m_userdao.getUserByName(it.value()->username);


        qDebug() << "新密码:::::" << newPwd;
        qDebug() << "确认密码:::::" << confirmPwd;
        qDebug() << "老密码:::::" << oldPwd;
        qDebug() << "数据库存储密码:::::" << user->password;


        //判断输入的老密码是否正确
        if (user->password != oldPwd)
        {
            qDebug() << "旧密码错误，请确认后重新输入";
            auto result = Result::createShart(ErrorCode::Error, "旧密码错误，请确认后重新输入", njson::object());
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
        }
        //判断新密码与老密码是否一样
        if (newPwd != confirmPwd)
        {
            qDebug() << "两次输入密码不一致";
            auto result = Result::createShart(ErrorCode::Error, "两次输入密码不一致", njson::object());
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
        }

        bool ok = m_userdao.slot_upDataPwd(newPwd, user->username);
        if (ok)
        {
            qDebug() << "密码修改成功";
            return QHttpServerResponse("application/json", "密码修改成功");
        }

        return QHttpServerResponse("application/json",
            QByteArray::fromStdString(
                Result::createShart(ErrorCode::Success, "密码修改成功", {})->toJson().dump()
            ));
    }



    auto resetInfo(const QHttpServerRequest& req)
    {
        auto json = njson::parse(req.body().toStdString());
        //auto& id = json["user_id"];

        QString usernameEdit = json["usernameEdit"];
        QString phoneEdit = json["phoneEdit"];
        QString emailEdit = json["emailEdit"];
        QString header = json["header"];
        // quint32 userId = json["user_id"];

        // 从 JSON 中提取值并存储到 QMap                                //!!!!!!重点，必看
        userInfoMap["usernameEdit"] = usernameEdit;             //!!!!!!重点，必看
        userInfoMap["phoneEdit"] = phoneEdit;               //!!!!!!重点，必看
        userInfoMap["emailEdit"] = emailEdit;                   //!!!!!!重点，必看
        userInfoMap["header"] = header;                         //!!!!!!重点，必看


        //获取token
        auto& headers = req.headers();
        QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！

        qDebug() << "更新资料获取的token：" << header;

        //查找头ken，返回迭代器，通过it.value访问user。在查找user
        auto it = LoginController::m_caches.find(header);
        // 增加迭代器有效性判断
        if (it == LoginController::m_caches.end()) {
            qDebug() << "没有找到了客户端发来的token" << token;
            // 处理没找到的情况，比如返回错误响应
            return QHttpServerResponse("application/json",
                QByteArray::fromStdString(
                    Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
                ));
        }
        else
        {
            qDebug() << "找到了更新资料客户端发来的token" << header;
        }
        auto user = m_userdao.getUserByName(it.value()->username);


        qDebug() << "nicknameEdit:::::" << usernameEdit;
        qDebug() << "phoneEdit:::::" << phoneEdit;
        qDebug() << "emailEdit:::::" << emailEdit;
        qDebug() << "header:::::" << header;


        bool ok = m_userdao.slot_upUserData(user->username);
        if (ok)
        {
            qDebug() << "更新资料成功";
            return QHttpServerResponse("application/json", "更新资料成功");
        }

        return QHttpServerResponse("application/json",
            QByteArray::fromStdString(
                Result::createShart(ErrorCode::Success, "更新资料成功", {})->toJson().dump()
            ));

    }


    auto userListInfo(const QHttpServerRequest& req)
    {
        //// 获取token
        //    auto & headers = req.headers();
        //QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！
        //auto it = LoginController::m_caches.find(token);
        //// 增加迭代器有效性判断
        //if (it == LoginController::m_caches.end()) {
        //    qDebug() << "没有找到了客户端发来的token" << token;
        //    // 处理没找到的情况，比如返回错误响应
        //    return QHttpServerResponse("application/json",
        //        QByteArray::fromStdString(
        //            Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
        //        ));
        //}
        //else
        //{
        //    qDebug() << "找到了客户端发来的token" << token;
        //}

        auto query=req.query();    //获取查询参数
        auto user = std::make_shared<User>();
        if (query.hasQueryItem("username")) {
            user->username = query.queryItemValue("username");
        }
        if (query.hasQueryItem("nick_name")) {
            user->nick_name = query.queryItemValue("nick_name");
        }
        if (query.hasQueryItem("phone_number")) {
            user->phone_number = query.queryItemValue("phone_number");
        }
        if (query.hasQueryItem("email")) {
            user->email = query.queryItemValue("email");
        }
        if (query.hasQueryItem("is_active")) {
            user->is_active = query.queryItemValue("is_active").toInt();
        }

        if (query.hasQueryItem("begin_time") && query.hasQueryItem("end_time")) {
            user->register_time = query.queryItemValue("register_time");
            user->login_time = query.queryItemValue("login_time");
        }

       auto users= m_userdao.getUserInfo(user);

       auto result = Result::createShart(ErrorCode::Success, "登陆成功", users);

       return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

    }



    //添加用户
    auto addUser(const QHttpServerRequest &req)
    {
        //解析请求体
        std::shared_ptr<User> user=njson::parse(req.body().toStdString());

        if (user->username.isEmpty())
        {
            QHttpServerResponse("application/json", "用户名不能为空，必填项");
            qDebug() << "用户名不能为空，必填项";
        }  if (user->nick_name.isEmpty())
        {
            QHttpServerResponse("application/json", "昵称不能为空，必填项");
            qDebug() << "用户名不能为空，必填项";
        }  if (user->password.isEmpty())
        {
            QHttpServerResponse("application/json", "密码不能为空，必填项");
            qDebug() << "用户名不能为空，必填项";
        }

      
        auto username=m_userdao.getUserByName(user->username);
        if (username)
        {
            if (username->username == user->username)    //username，user分别是从数据库，客户端里面的username
            {
                return QHttpServerResponse("application/json", "用户名已存在，换一个试试吧");

            }
        }
        auto phonenumberUser = m_userdao.getUserByPhoneNumber(user->phone_number);
        if (phonenumberUser)
        {
            if (phonenumberUser->phone_number == user->phone_number)    //username，user分别是从数据库，客户端里面的username
            {
                return QHttpServerResponse("application/json", "手机号已存在，换一个试试吧");

            }
        }
        auto nickneme=m_userdao.getUserBynickName(user->nick_name);
        if (nickneme)
        {
            if (nickneme->nick_name == user->nick_name)    //username，user分别是从数据库，客户端里面的username
            {
                return QHttpServerResponse("application/json", "该昵称已存在，换一个试试吧");

            }
        }
      
        m_userdao.insertUser(user);

        auto result = Result::createShart(ErrorCode::Success, "插入用户成功", user);
        return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
    }

    auto delUser(quint32 userId)
    {
        auto user= std::make_shared<User>();
        user->user_id = userId;

        if (m_userdao.deleteUser(user))
        {

            auto result = Result::createShart(ErrorCode::Success, "删除用户成功", user);
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));//向客户端返回数据
        }
        return QHttpServerResponse("application/json", "删除失败");
    }



private:

protected:
	virtual void registerRoute(QHttpServer* server)override
	{
        server->route("/resetPwd", QHttpServerRequest::Method::Put, [this](const QHttpServerRequest& req) {
            try
            {

                return resetPwd(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });

        server->route("/resetInfo", QHttpServerRequest::Method::Put, [this](const QHttpServerRequest& req) {
            try
            {

                return resetInfo(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });


        server->route("/getUserListInfo", QHttpServerRequest::Method::Get, [this](const QHttpServerRequest& req) {
            try
            {
                auto query = req.query();    //获取查询参数

                auto items = query.queryItems();  // 在通过 queryItems 获取键值对列表，再遍历
                for (auto& it : items)            //遍历键值对列表
                {
                    qDebug() << it.first << it.second;  //it.first表示键，it.second表示值
                }
                qDebug() << "客户端发送过来的查询参数：";

                return userListInfo(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });


        server->route("/addUser", QHttpServerRequest::Method::Post, [this](const QHttpServerRequest& req) {
            try
            {
                return addUser(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });



        server->route("/delUser", QHttpServerRequest::Method::Delete, [this](quint32 userId,const QHttpServerRequest& req) {
            try
            {
                return delUser( userId);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });




	}

};



