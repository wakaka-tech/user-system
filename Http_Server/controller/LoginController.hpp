#pragma once
#include"ControllerApi.hpp"
#include"base/json-hdy/json.hpp"
#include"base/Result.hpp"
#include <QUuid>
#include<QMap>
#include<QString>
#include"dao/UserDao.h"


//static QMap<QString, std::shared_ptr<User>> m_caches;  //容器,存储token,后续通过token验证来返回属于该token的user
class LoginController:public ControllerApi
{

    CONTROLLER_INIT(LoginController)
private:
    UserDao m_userdao;
    
public:
   // inline static QMap<QString, QString> userInfoMap;               //!!!!!!重点，必看
    inline static QMap<QString, std::shared_ptr<User>> m_caches;


    auto login(const QHttpServerRequest& req)
    {
        if (req.body().isEmpty()) {
            qDebug() << "QHttpServer中req没有数据";
            // 返回错误响应，如空请求的提示
            auto result= Result::createShart(ErrorCode::Error, "Request body is empty", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            return QHttpServerResponse("application/json", result->toJson());
        }
       
        std::shared_ptr<User> loginUserInfo = njson::parse(req.body().toStdString());//!!!!!!!!!!!!!!!!!!!!!!!!
        auto user = m_userdao.getUserByName(loginUserInfo->username);
        if (!user)
        {
            auto result = Result::createShart(ErrorCode::Error, "用户不存在，请先注册用户", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray 
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

           // return QHttpServerResponse("用户不存在，请先注册用户", QHttpServerResponse::StatusCode::BadRequest);;
        }
        qDebug() << "找到用户";
        if (!(loginUserInfo->password == user->password))
        {
            auto result = Result::createShart(ErrorCode::Error, "用户密码不正确", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

            //return QHttpServerResponse("用户密码不正确", QHttpServerResponse::StatusCode::Ok);;
        }

        auto result = Result::createShart(ErrorCode::Success, "登陆成功", njson::object());
        //返回token!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        auto token = QUuid::createUuid().toString();
        qDebug() << "存储token值：：：：：：：" << token;
        result->setData({ {"token",token} });                //调用函数setdata并设置数据
        result->setMessage("登录成功！！！！！！！！");     //调用函数setdata并设置数据
        m_caches.insert(token, user);       //m_caches存储token数据, 并目将user作为值

     /*   调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
        错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
        想要获取什么数据直接，将该数据写到QHttpServerResponse里面作为第二参数*/
        return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
      
        qDebug() <<"用户信息："<< req.body();
        return QHttpServerResponse("登录中。。。请稍后", QHttpServerResponse::StatusCode::Ok);
    }

    auto reg(const QHttpServerRequest& req)
    {
        std::shared_ptr<User> regUserInfo = njson::parse(req.body());//!!!!!!!!!!!!!!!!!!!!!!!!

        if (regUserInfo->username.isEmpty())
        {
            auto result = Result::createShart(ErrorCode::Error, "用户名不能为空", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

            //return QHttpServerResponse("用户名不能为空", QHttpServerResponse::StatusCode::BadRequest);
        }
        if (regUserInfo->password.isEmpty())
        {
            auto result = Result::createShart(ErrorCode::Error, "密码不能为空", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

            //return QHttpServerResponse("密码不能为空", QHttpServerResponse::StatusCode::BadRequest);
        }
        auto user = m_userdao.getUserByName(regUserInfo->username);
        if (user)
        {
            auto result = Result::createShart(ErrorCode::Error, "用户已经存在，换一个试试吧", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

            //return QHttpServerResponse("用户已经存在，换一个试试吧", QHttpServerResponse::StatusCode::Ok);;
        }

        if (m_userdao.createNewUser(regUserInfo))
        {
            auto result = Result::createShart(ErrorCode::Error, "注册成功", njson::object());
            //调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
            // 错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
            return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));

            //return QHttpServerResponse("注册成功", QHttpServerResponse::StatusCode::BadRequest);
        }
        return QHttpServerResponse("注册失败", QHttpServerResponse::StatusCode::BadRequest);
    }


    auto getInfo(const QHttpServerRequest& req)
    {//获取token
        auto& headers = req.headers();
        QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！

        auto it = m_caches.find(token);
        // 增加迭代器有效性判断
        if (it == m_caches.end()) {
            qDebug() << "没有找到了客户端发来的token" << token;
            // 处理没找到的情况，比如返回错误响应
            return QHttpServerResponse("application/json",
                QByteArray::fromStdString(
                    Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
                ));
        }
        else
        {
            qDebug() << "找到了客户端发来的token" << token;
        }
        auto user = m_userdao.getUserByName(it.value()->username);

        auto result = Result::createShart(ErrorCode::Success, "登陆成功", user);
        
        qDebug() << "nick_name:"<<user->username;
        qDebug() << "nick_name:"<<user->password;
        qDebug() << "nick_name:"<<user->email;
        qDebug() << "nick_name:"<<user->phone_number;
        qDebug() << "nick_name:"<<user->register_time;


        /*   调用toJson函数，返回m_json（njson类型）,最终以json类型将传入的信息输出
           错误修复：将 njson 对象转换为 JSON 字符串，再转换为 QByteArray
           想要获取什么数据直接，将该数据写到QHttpServerResponse里面作为第二参数*/
        return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
    }

#if 0
    //*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/
    //个人中心，重置密码以及更改个人信息
    //*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/*/
   //auto resetPwd(const QHttpServerRequest& req)
   // {
   //     auto json = njson::parse(req.body().toStdString());
   //     //auto& id = json["user_id"];

   //     QString oldPwd = json["oldPwd"];
   //     QString newPwd = json["newPwd"];
   //     QString confirmPwd = json["confirmPwd"];
   //     QString header = json["header"];
   //    // quint32 userId = json["user_id"];

   //   
   //     //获取token
   //      auto& headers = req.headers();
   //     QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！

   //     qDebug() << "重置密码获取的token：" << header;

   //     //查找头ken，返回迭代器，通过it.value访问user。在查找user
   //     auto it = m_caches.find(header);
   //     // 增加迭代器有效性判断
   //     if (it == m_caches.end()) {
   //         qDebug() << "没有找到了客户端发来的token" << token;
   //         // 处理没找到的情况，比如返回错误响应
   //         return QHttpServerResponse("application/json",
   //             QByteArray::fromStdString(
   //                 Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
   //             ));
   //     }
   //     else
   //     {
   //         qDebug() << "找到了重置密码客户端发来的token" << header;
   //     }
   //     auto user = m_userdao.getUserByName(it.value()->username);


   //     qDebug() << "新密码:::::" << newPwd;
   //     qDebug() << "确认密码:::::" << confirmPwd;
   //     qDebug() << "老密码:::::" << oldPwd;
   //     qDebug() << "数据库存储密码:::::" << user->password;


   //     //判断输入的老密码是否正确
   //     if (user->password != oldPwd)
   //     {
   //         qDebug() << "旧密码错误，请确认后重新输入";
   //         auto result = Result::createShart(ErrorCode::Error, "旧密码错误，请确认后重新输入", njson::object());
   //         return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
   //     }
   //     //判断新密码与老密码是否一样
   //     if (newPwd != confirmPwd)
   //     {
   //         qDebug() << "两次输入密码不一致";
   //         auto result = Result::createShart(ErrorCode::Error, "两次输入密码不一致", njson::object());
   //         return QHttpServerResponse("application/json", QByteArray::fromStdString(result->toJson().dump()));
   //     }

   //     bool ok = m_userdao.slot_upDataPwd(newPwd, user->username);
   //     if (ok)
   //     {
   //         qDebug() << "密码修改成功";
   //         return QHttpServerResponse("application/json", "密码修改成功");
   //     }

   //     return QHttpServerResponse("application/json",
   //         QByteArray::fromStdString(
   //             Result::createShart(ErrorCode::Success, "密码修改成功", {})->toJson().dump()
   //         ));

   // }


   // auto resetInfo(const QHttpServerRequest& req)
   // {
   //     auto json = njson::parse(req.body().toStdString());
   //     //auto& id = json["user_id"];

   //     QString nicknameEdit = json["nicknameEdit"];
   //     QString phoneEdit = json["phoneEdit"];
   //     QString emailEdit = json["emailEdit"];
   //     QString header = json["header"];
   //     // quint32 userId = json["user_id"];
  

   //     // 从 JSON 中提取值并存储到 QMap                                //!!!!!!重点，必看
   //     userInfoMap["nicknameEdit"] = nicknameEdit;             //!!!!!!重点，必看
   //     userInfoMap["phoneEdit"] = phoneEdit;               //!!!!!!重点，必看
   //     userInfoMap["emailEdit"] = emailEdit;                   //!!!!!!重点，必看
   //     userInfoMap["header"] = header;                         //!!!!!!重点，必看

   //     

   //      //获取token
   //     auto& headers = req.headers();
   //     QString token = headers.value("Authorization").toByteArray();   //通过“Authorization”获取客户端发送的token！！！

   //     qDebug() << "更新资料获取的token：" << header;

   //     //查找头ken，返回迭代器，通过it.value访问user。在查找user
   //     auto it = m_caches.find(header);
   //     // 增加迭代器有效性判断
   //     if (it == m_caches.end()) {
   //         qDebug() << "没有找到了客户端发来的token" << token;
   //         // 处理没找到的情况，比如返回错误响应
   //         return QHttpServerResponse("application/json",
   //             QByteArray::fromStdString(
   //                 Result::createShart(ErrorCode::Error, "Token 无效", {})->toJson().dump()
   //             ));
   //     }
   //     else
   //     {
   //         qDebug() << "找到了更新资料客户端发来的token" << header;
   //     }
   //     auto user = m_userdao.getUserByName(it.value()->username);


   //     qDebug() << "nicknameEdit:::::" << nicknameEdit;
   //     qDebug() << "phoneEdit:::::" << phoneEdit;
   //     qDebug() << "emailEdit:::::" << emailEdit;
   //     qDebug() << "header:::::" << header;


   //     bool ok = m_userdao.slot_upUserData(user->username);
   //     if (ok)
   //     {
   //         qDebug() << "更新资料成功";
   //         return QHttpServerResponse("application/json", "更新资料成功");
   //     }

   //     return QHttpServerResponse("application/json",
   //         QByteArray::fromStdString(
   //             Result::createShart(ErrorCode::Success, "更新资料成功", {})->toJson().dump()
   //         ));

   // }
#endif

protected:
	//子类初始化路由
    virtual void registerRoute(QHttpServer* server)override {
        server->route("/login", QHttpServerRequest::Method::Post, [this](const QHttpServerRequest& req) {
            try
            {
                return login(req);
            }
            catch (const std::exception&e)
            {
                qDebug() << e.what();
            }
        });

        server->route("/reg", QHttpServerRequest::Method::Post, [this](const QHttpServerRequest& req) {
            try
            {
                return reg(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });

        server->route("/getInfo", QHttpServerRequest::Method::Get, [this](const QHttpServerRequest& req) {
            try
            {
                return getInfo(req);
            }
            catch (const std::exception& e)
            {
                qDebug() << e.what();
            }
            });

#if 0

        //个人中心更改信息以及密码修改
       /* server->route("/resetPwd", QHttpServerRequest::Method::Put, [this](const QHttpServerRequest& req) {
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
            });*/
#endif

    }

};



