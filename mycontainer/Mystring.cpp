
#include <iostream>
#include <cstring>   // 用于 strlen, strcpy, strcat
#include <utility>   // 用于 std::move
#include <stdexcept> // 用于 std::out_of_range (可选的异常)

class MyString{
public:
    // 1.构造函数
    // 默认构造函数
    // MyString(): size_(0), cap_(0), data_(nullptr){};     // 错误代码: data_为nullptr时，很多操作不安全
    MyString() : size_(0), cap_(1), data_(new char[1]) {    // 正确代码: 创建一个有效的空字符串，至少能存放'\0'
        data_[0] = '\0';
    }
    
    // 从 C-风格字符串构造
    // MyString(const char* str){
    //     size_ = getLen(str);
    //     cap_ = size_;
    //     data_ = new char[size_];
    //     strcpy(data_, str);
    // }
    MyString(const char* str) {
        if (str == nullptr) {
            size_ = 0;
            cap_ = 1;
            data_ = new char[1];
            data_[0] = '\0';
        } else {
            size_ = std::strlen(str);
            // cap_ = size_;                    // 错误代码: 容量没有为末尾的'\0'留出空间
            cap_ = size_ + 1;                   // 正确代码: 必须为'\0'分配空间
            // data_ = new char[size_];         // 错误代码: 分配的内存不足，会导致strcpy缓冲区溢出
            data_ = new char[cap_];             // 正确代码: 分配足够的内存
            std::strcpy(data_, str);
        }
    }

    // 2.析构函数
    // ~MyString(){
    //     if(data_ != nullptr){
    //         char* temp = data_;
    //         data_ = nullptr;
    //         delete[] temp;
    //     }
    //     size_ = 0;
    //     cap_ = 0;
    // }
    ~MyString() {
        // if(data_ != nullptr){                // 这种写法虽然没错，但可以更简洁
        //     char* temp = data_;
        //     data_ = nullptr;
        //     delete[] temp;
        // }
        delete[] data_;                         // 正确代码: 直接释放data_指向的内存即可
    }

    // 3. 拷贝构造函数 (深拷贝)
    // MyString(const MyString& other){
    //     size_ = other.size_;
    //     cap_ = other.cap_;
    //     data_ = new char[other.size_];
    //     strcpy(data_, other.data_);
    // }
    MyString(const MyString& other) {
        size_ = other.size_;
        cap_ = other.cap_;
        // data_ = new char[other.size_];       // 错误代码: 分配的内存不足，会导致strcpy缓冲区溢出
        data_ = new char[cap_];                 // 正确代码: 按容量分配内存
        std::strcpy(data_, other.data_);
    }
    
    // 4. 移动构造函数 (浅拷贝/资源窃取)
    // MyString(MyString&& other){
    //     size_ = other.size_;
    //     cap_ = other.cap_;
    //     data_ = other.data_;
    //     other.size_ = 0;
    //     other.cap_ = 0;
    //     other.data_ = nullptr;
    // }
    // MyString(MyString&& other){
    MyString(MyString&& other) noexcept { // 正确代码: 移动操作应标记为noexcept，这很重要
        size_ = other.size_;
        cap_ = other.cap_;
        data_ = other.data_;
        
        // 将被移动的对象置于有效的、可析构的状态
        other.size_ = 0;
        other.cap_ = 0;
        other.data_ = nullptr; // 关键：防止other析构时释放我们已经"窃取"的内存
    }


    // 5. 拷贝赋值运算符
    // MyString& operator=(const MyString& other){
    //     if(this != &other){
    //         size_ = other.size_;
    //         cap_ = other.cap_;
    //         data_ = new char[other.size_];
    //         strcpy(data_, other.data_);
    //     }
    //     return *this;
    // }
    MyString& operator=(const MyString& other) {
        if (this != &other) { // 防止自赋值
            // 错误代码: 没有释放旧内存，直接分配新内存，导致内存泄漏
            // size_ = other.size_;
            // cap_ = other.cap_;
            // data_ = new char[other.size_];
            // strcpy(data_, other.data_);

            // 正确代码:
            delete[] data_; // 1. 先释放当前对象管理的内存

            size_ = other.size_;
            cap_ = other.cap_;
            data_ = new char[cap_]; // 2. 分配足够的新内存
            std::strcpy(data_, other.data_); // 3. 复制内容
        }
        return *this;
    }


    // 6. 移动赋值运算符
    // MyString&& operator=(MyString&& other){
    //     if(this != &other){
    //         size_ = other.size_;
    //         cap_ = other.cap_;
    //         data_ = other.data_;
    //         other.size_ = 0;
    //         other.cap_ = 0;
    //         other.data_ = nullptr;
    //     }
    //     return *this;
    // }
    // MyString&& operator=(MyString&& other){ // 错误代码: 赋值运算符应返回左值引用 MyString&
    MyString& operator=(MyString&& other) noexcept { // 正确代码: 返回 MyString& 并标记为 noexcept
        if (this != &other) {
            // 错误代码: 同样存在内存泄漏问题，没有释放旧内存
            // size_ = other.size_;
            // cap_ = other.cap_;
            // data_ = other.data_;
            // other.size_ = 0;
            // other.cap_ = 0;
            // other.data_ = nullptr;

            // 正确代码:
            delete[] data_; // 1. 先释放当前对象管理的内存

            size_ = other.size_; // 2. "窃取"资源
            cap_ = other.cap_;
            data_ = other.data_;

            other.size_ = 0; // 3. 将源对象置于有效状态
            other.cap_ = 0;
            other.data_ = nullptr;
        }
        return *this;
    }


    // 7. 从 C-风格字符串赋值
    // MyString& operator=(const char* str){
    //     size_ = getLen(str);
    //     cap_ = size_;
    //     data_ = const_cast<char*>(str);
    //     return *this;
    // }
    MyString& operator=(const char* str) {
        // 错误代码: 使用字面量极其危险！这使得data_指向了一个外部的、可能是只读的内存区域。
        // 当析构函数尝试delete[] data_时，程序会崩溃。
        // size_ = getLen(str);
        // cap_ = size_;
        // data_ = const_cast<char*>(str);
        
        // 正确代码: 必须进行深拷贝
        delete[] data_;
        if (str == nullptr) {
            size_ = 0;
            cap_ = 1;
            data_ = new char[1];
            data_[0] = '\0';
        } else {
            size_ = std::strlen(str);
            cap_ = size_ + 1;
            data_ = new char[cap_];
            std::strcpy(data_, str);
        }
        return *this;
    }

    // 8. 核心功能函数
    size_t size() const { return size_; }
    size_t capacity() const { return cap_; }
    const char* c_str() const {
        return data_ ? data_ : ""; // C++三元运算符：如果data_不是空指针，返回data_，否则返回""
    }


     // 9. 下标访问运算符 (operator[])
    char& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("MyString::operator[] index out of range");
        }
        return data_[index];
    }
    
    const char& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("MyString::operator[] index out of range");
        }
        return data_[index];
    }

    // 10. 字符串拼接运算符 (operator+)
    MyString operator+(const MyString& rhs) const {
        // 创建一个足够大的新MyString来存放结果
        char* new_buffer = new char[this->size_ + rhs.size_ + 1];
        
        // 先拷贝左操作数的内容
        std::strcpy(new_buffer, this->data_);
        
        // 再拼接右操作数的内容
        std::strcat(new_buffer, rhs.data_);
        
        // 使用这个 new_buffer 创建一个新的 MyString 对象
        MyString result(new_buffer);
        
        // 释放临时 buffer
        delete[] new_buffer;
        
        return result; // 返回这个新创建的对象（会触发移动构造）
    }

    // 将全局函数 operator<< 声明为本类的友元
    // friend std::ostream& operator<<(std::ostream& os, const MyString& str);

private:
    size_t size_; // 使用 size_t 更标准
    size_t cap_;
    char* data_;
};

// 11. 流插入运算符 (operator<<)，必须是全局函数
std::ostream& operator<<(std::ostream& os, const MyString& str) {
    os << str.c_str(); // 直接使用公有的 str.c_str() 方法,就不再需要被声明为friend,这更符合封装的设计原则。
    return os;
}


// --- 测试代码 ---
int main() {
    std::cout << "--- 1. 构造函数测试 ---" << std::endl;
    MyString s1;
    std::cout << "s1 (默认构造): \"" << s1 << "\"" << std::endl;
    MyString s2 = "Hello";
    std::cout << "s2 (\"Hello\"): \"" << s2 << "\"" << std::endl;

    std::cout << "\n--- 2. 拷贝构造与拷贝赋值测试 ---" << std::endl;
    MyString s3 = s2; // 拷贝构造
    std::cout << "s3 (拷贝构造自 s2): \"" << s3 << "\"" << std::endl;
    MyString s4;
    s4 = s3; // 拷贝赋值
    std::cout << "s4 (拷贝赋值自 s3): \"" << s4 << "\"" << std::endl;
    s4 = s4; // 自我赋值测试
    std::cout << "s4 (自我赋值后): \"" << s4 << "\"" << std::endl;
    
    std::cout << "\n--- 3. 移动构造与移动赋值测试 ---" << std::endl;
    MyString s5 = std::move(s2); // 移动构造
    std::cout << "s5 (移动构造自 s2): \"" << s5 << "\"" << std::endl;
    std::cout << "s2 (被移动后): \"" << s2 << "\" (size: " << s2.size() << ")" << std::endl;
    MyString s6;
    s6 = std::move(s3); // 移动赋值
    std::cout << "s6 (移动赋值自 s3): \"" << s6 << "\"" << std::endl;
    std::cout << "s3 (被移动后): \"" << s3 << "\" (size: " << s3.size() << ")" << std::endl;
    
    std::cout << "\n--- 4. C-风格字符串赋值测试 ---" << std::endl;
    s1 = "World";
    std::cout << "s1 (赋值 \"World\"): \"" << s1 << "\"" << std::endl;
    
    std::cout << "\n--- 5. 下标访问测试 ---" << std::endl;
    s1[0] = 'w';
    std::cout << "s1 (修改 s1[0] 后): \"" << s1 << "\"" << std::endl;
    const MyString s_const = "Constant";
    std::cout << "s_const[0]: " << s_const[0] << std::endl;
    // s_const[0] = 'c'; // 这行代码如果取消注释，会导致编译错误，因为 s_const 是常量

    std::cout << "\n--- 6. 字符串拼接测试 ---" << std::endl;
    MyString s_hello = "Hello, ";
    MyString s_world = "world!";
    MyString s_greeting = s_hello + s_world;
    std::cout << "s_hello + s_world = \"" << s_greeting << "\"" << std::endl;

    std::cout << "\n--- 7. 连续操作测试 ---" << std::endl;
    MyString a = "a", b = "b", c = "c";
    c = a + b;
    std::cout << "c = a + b: \"" << c << "\"" << std::endl;

    return 0;
}