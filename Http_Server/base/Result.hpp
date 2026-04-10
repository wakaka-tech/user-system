#pragma once
#include<QJsonDocument>
#include"json-hdy/json.hpp"

#include"ErrorCode.hpp"
class Result
{
public:
	njson m_json;
	Result(ErrorCode code,const QString&msg,const njson&data){
		setCode(code);
		setMessage(msg);
		setData(data);
	}


	static std::shared_ptr<Result>createShart(ErrorCode code, const QString& msg, const njson& data)
	{
		return  std::make_shared<Result>(code, msg, data);
	}

	void setCode(ErrorCode code) { m_json["code"] = static_cast<quint32>(code); }
	void setMessage(const QString& msg) { m_json["message"] = msg; }
	void setData(const njson& data) { m_json["data"] = data;} 
	const njson& toJson()const { return m_json; }

};