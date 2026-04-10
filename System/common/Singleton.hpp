#pragma once

#include <iostream>
#include <mutex>

#define DISABLE_COPY(CLASS)\
	public:\
	CLASS(const CLASS& other) = delete;\
	CLASS& operator=(const CLASS& other) = delete

template <typename T>
class Singleton
{
protected:
	Singleton() {}
public:
	DISABLE_COPY(Singleton);

	~Singleton() {
		std::cout << "destroyed " << typeid(T).name() << std::endl;
	}

	static std::shared_ptr<T> instance() {
		std::call_once(s_once_flag, [&] {
				s_instance.reset(new T);
			});
		return s_instance;
	}

	void printAddress() const {
		std::cout << "address is : " << s_instance.get() << std::endl;
	}
private:
	inline static std::shared_ptr<T> s_instance;
	inline static std::once_flag s_once_flag;
};