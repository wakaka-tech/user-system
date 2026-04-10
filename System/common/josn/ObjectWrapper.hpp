#pragma once 

#include "nlohmann/json.hpp"

template<typename T>
class ObjectWrapper {
private:
	std::shared_ptr<T> m_ptr;
public:
	using ObjectType= T;
public:
	template<typename ...Args>
	static ObjectWrapper<T> createShared(Args&& ...args) {
		return std::make_shared<T>(std::forward<Args...>(args)...);
	}

	ObjectWrapper() = default;

	ObjectWrapper(const std::shared_ptr<T>& ptr)
		:m_ptr(ptr) {}

	ObjectWrapper(const ObjectWrapper<T>& other) 
		:m_ptr(other.m_ptr) {}

	ObjectWrapper(ObjectWrapper<T>&& other) noexcept
		:m_ptr(std::move(other.m_ptr)) {}

	ObjectWrapper& operator=(const ObjectWrapper<T>& other) {
		m_ptr = other.m_ptr;
		return *this;
	}

	ObjectWrapper& operator=(ObjectWrapper<T>&& other)noexcept {
		m_ptr = std::move(other.m_ptr);
		return *this;
	}

	void reset(T* ptr = nullptr) {
		m_ptr.reset(ptr);
	}

	std::shared_ptr<T> get()const {
		return m_ptr;
	}
public:
	T& operator*()const {
		return *m_ptr;
	}

	T* operator->()const {
		return m_ptr.get();
	}


	bool operator==(const ObjectWrapper<T>& other)const {
		return m_ptr == other.m_ptr;
	}

	bool operator!=(ObjectWrapper<T>&& other)const {
		return m_ptr != other.m_ptr;
	}

	/** object == nullptr */
	bool operator==(std::nullptr_t)const {
		return m_ptr == nullptr;
	}

	/** object != nullptr */
	bool operator!=(std::nullptr_t)const {
		return m_ptr != nullptr;
	}

	/** if(object) */
	explicit operator bool()const {
		return !!m_ptr;
	}
};

template<typename T>
using Object = ObjectWrapper<T>;

template<typename T>
using ObjectList = std::vector<Object<T>>;

template<typename T>
void to_json(nlohmann::json& j,const Object<T>& object) {
	j = *object;
}

template<typename T>
void from_json(const nlohmann::json& j, Object<T>& object) {
	if (object == nullptr) {
		object.reset(new T);
	}
	j.get_to(*object);
}


template<typename T>
void to_json(nlohmann::json& j,const std::shared_ptr<T>& ptr) {
	j = *ptr;
}

template<typename T>
void from_json(const nlohmann::json& j, std::shared_ptr<T>& ptr) {
	if (ptr == nullptr) {
		ptr.reset(new T);
	}
	j.get_to(*ptr);
}