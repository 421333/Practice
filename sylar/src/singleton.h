#ifndef __SYLAR_SINGLETON_H__
#define __SYLAR_SINGLETON_H__

#include <memory>

namespace sylar {
    // 普通版本的单例，适用于单模块使用
    template <typename T>
    class Singleton {
    public:
        static T* getInstance() {
            static T instance;  
            return &instance;
        }
    };

    // 智能指针版本的单例，一般用于跨模块使用
    template <typename T>
    class SingletonPtr {
    public:
        static std::shared_ptr<T> getInstance() {
            static std::shared_ptr<T> instance(new T());
            return instance;    
        }
    };
}

#endif // __SYLAR_SINGLETON_H__