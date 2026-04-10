#include "QJsonTypes.hpp"
#include "ObjectWrapper.hpp"

using njson = nlohmann::json;

/**
 * 非侵入式没有默认值的序列化和反序列化生成宏.
 */
#define NLOHMANN_JSON_FROM_HDY(v1) \
if (nlohmann_json_j.contains(#v1) && !nlohmann_json_j[#v1].is_null()) \
nlohmann_json_j.at(#v1).get_to(nlohmann_json_t.v1);

#define NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_HDY(Type, ...)  \
    inline void to_json(nlohmann::json& nlohmann_json_j, const Type& nlohmann_json_t)\
{ NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, __VA_ARGS__)) } \
    inline void from_json(const nlohmann::json& nlohmann_json_j, Type& nlohmann_json_t) \
{ NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_FROM_HDY, __VA_ARGS__)) }

/**
 * 非侵入式有默认值的序列化和反序列化生成宏.
 */
#define NLOHMANN_JSON_FROM_WITH_DEFAULT_HDY(v1)\
	if (nlohmann_json_j.contains(#v1) && !nlohmann_json_j[#v1].is_null())\
		nlohmann_json_j[#v1].get_to(nlohmann_json_t.v1);\
	else\
		nlohmann_json_t.v1= std::move(nlohmann_json_default_obj.v1);

#define NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT_HDY(Type, ...)  \
    inline void to_json(nlohmann::json& nlohmann_json_j, const Type& nlohmann_json_t)\
 { NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, __VA_ARGS__)) } \
    inline void from_json(const nlohmann::json& nlohmann_json_j, Type& nlohmann_json_t)\
 { Type nlohmann_json_default_obj{}; NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_FROM_WITH_DEFAULT_HDY, __VA_ARGS__)) }


