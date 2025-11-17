#include <string.h>

template<class T>
class MyVector{
public:
    MyVector():size_(0),cap_(0),data_(nullptr){};
    
    // MyVector(int size){
    //     size_ = size;
    //     cap_ = size_;
    //     data_ = new T[cap_];    T[cap_] 会调用 T 的默认构造函数 cap_ 次来初始化数组中的每个对象。所以这些对象已经被初始化了。
    //     for(int i = 0; i < cap_; i++){
    //         memset(data_, 0, cap_);  正确的字节数应该是 sizeof(T) * cap_
    //     }
    // }
    // 修正后的代码
    explicit MyVector(size_t size) : size_(size), cap_(size), data_(new T[size]) {
        // new T[size] 已经调用了 T 的默认构造函数 size 次
        // 不需要任何额外的初始化
    }
    // 添加 explicit 关键字是个好习惯，防止 MyVector v = 5; 这样的隐式转换。

    // 另一种意图的实现
    explicit MyVector(size_t capacity) : size_(0), cap_(capacity), data_(new T[capacity]) {}

    // MyVector(const MyVector& other){
    //     size_ = other.size_;
    //     cap_ = other.cap_;
    //     data_ = new T[cap_];
    //                                                    对于复杂的 C++ 对象 (如 MyString, std::string, 或任何含有指针、需要管理资源的类)：使用 memcpy 是灾难性的。如果是复杂对象，内含指针，则会出现对指针进行拷贝（浅拷贝，指向同一块内容）
    //     memcpy(data_, other.data_, sizeof(T) * cap_);  对于 int, char, double 等内置类型 (POD - Plain Old Data)：使用 memcpy 没有问题，因为它们没有构造函数或析构函数，按位复制就等于逻辑复制。
    // }
    // 修正后的代码
    MyVector(const MyVector<T>& other)
        : size_(other.size_), cap_(other.cap_), data_(new T[other.cap_]) {
        
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i]; // 这里会调用 T 的拷贝赋值操作符
        }
    }
    // 注意: `new T[other.cap_]` 已经默认构造了对象，然后 for 循环再用赋值覆盖。

    // 当你操作的不是简单的字节，而是 C++ 对象时，忘记 memcpy, memset, realloc 这些 C 函数。你应该使用 new (构造)、delete (析构)、拷贝/移动构造函数和拷贝/移动赋值运算符来与对象交互。
    

    MyVector& operator=(const MyVector& other){
        if(this != &other){
            delete[] data_;

            size_ = other.size_;    
            cap_ = other.cap_;
            data_ = new T[cap_];

            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i]; // 逐个拷贝赋值
            }
        }
        return *this;
    }

    MyVector(MyVector&& other) noexcept {
            size_ = other.size_;
            cap_ = other.cap_;
            data_ = other.data_;

            other.size_ = 0;
            other.cap_ = 0;
            other.data_ = nullptr;
    }


    MyVector& operator=(MyVector&& other) noexcept {
        if(this != &other){
            delete[] data_;

            size_ = other.size_; 
            cap_ = other.cap_;
            data_ = other.data_;

            other.size_ = 0;
            other.cap_ = 0;
            other.data_ = nullptr;
    
        }
        return *this;
    }

    void push_back(const T& val){
        if(size_ >= cap_){
            expand_();
        }
        data_[size_] = val; // 拷贝赋值
        size_++;
    }

    void push_back(T&& val){
        if(size_ >= cap_){
            expand_();
        }
        data_[size_] = std::move(val); // 移动赋值
        size_++;
    }

    void pop_back(){
        if (size_ > 0) {
            size_--;
        }   
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    size_t size() const { return size_; }
    size_t capacity() const { return cap_; }

    ~MyVector(){
        delete[] data_;
    }
private:
    void expand_(){
        int newcap = cap_ == 0 ? 1 : 2 * cap_; 
        T* newdata = new T[newcap];
        for(int i = 0; i < size_; i++){
            // newdata[i] = data_[i];
            newdata[i] = std::move(data_[i]); // 优先使用移动赋值
        }
        
        delete[] data_;

        cap_ = newcap;
        data_ = newdata;
    }
private:
    size_t size_;
    size_t cap_;
    T* data_;
};