


#include <cstdint>
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>

class MyString{
private:
    uint32_t size_;
    uint32_t cap_;
    char* data_;
public:
    uint32_t getSize() const {return size_;}
    uint32_t getCapacity() const {return cap_;}
    const char* c_str() const {return data_;}

    MyString():size_(0),cap_(1),data_(new char[1]){
        data_[0] = {'\0'};
    }
    MyString(const char* str){
        size_ = 0;
        while(str[size_] != '\0'){
            size_++;
        }
        cap_ = size_+ 1;
        data_ = new char[cap_];
        memcpy(data_, str, cap_);
    }
    MyString(const std::string& str){
        size_ = str.size();
        cap_ = size_+1;
        data_ = new char[cap_];
        memcpy(data_, str.data(), cap_);
    }
    MyString(const MyString& other){
        size_ = other.size_;
        cap_ = other.cap_;
        data_ = new char[cap_];
        memcpy(data_, other.data_, cap_);
    }
    MyString(MyString&& other) noexcept{
        size_ = other.size_;
        cap_ = other.cap_;
        data_ = other.data_;
        other.size_ = 0;
        other.cap_ = 0;
        other.data_ = nullptr;
    }
    MyString& operator=(const MyString& other){
        if(this != &other){
            // !!!释放旧资源
            delete [] data_;

            size_ = other.size_;
            cap_ = other.cap_;
            data_ = new char[cap_];
            memcpy(data_, other.data_, cap_);
        }
        return *this;
    }
    MyString& operator=(MyString&& other) noexcept{
        if(this != &other){
            // !!!释放旧资源
            delete [] data_;

            size_ = other.size_;
            cap_ = other.cap_;
            data_ = other.data_;
            other.size_ = 0;
            other.cap_ = 0;
            other.data_ = nullptr;
        }
        return *this;
    }


    ~MyString() {
        delete[] data_;
    }
};

int main(){
    MyString str("12345"); // 现在完全正确
    MyString str2 = str;   // 调用拷贝构造

    MyString str3;
    str3 = str2; // 调用拷贝赋值

    MyString str4 = std::move(str); // 调用移动构造

    std::cout << "str2: " << str2.c_str() << std::endl;
    std::cout << "str3: " << str3.c_str() << std::endl;
    std::cout << "str4: " << str4.c_str() << std::endl;
    // str 在移动后处于有效但未指定的状态，这里它的 c_str() 可能是空字符串
    std::cout << "str after move: " << str.c_str() << std::endl; 

}