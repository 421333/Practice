

template<typename T>
class UniquePtr{
public:
    explicit UniquePtr(T* ptr = nullptr):ptr_(ptr) { }

    ~UniquePtr(){
        if(ptr_!=nullptr){
            delete ptr_;
        }
    }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other)  noexcept {
        ptr_ = other.ptr_;
        other.ptr_ = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other)  noexcept {
        if(this != &other){
            // 1. 先释放自己当前管理的资源 
            // 在接管新指针之前，必须先 delete 自己当前持有的指针。
            delete ptr_; 
            
            // 2. 再从 other 窃取资源
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T& operator*() const{
        return *ptr_;
    }

    T* operator->() const{
        return ptr_;
    }

    explicit operator bool() const noexcept { 
        return ptr_ != nullptr;
    }


    T* get() const noexcept {
        return ptr_;
    }

    T* release() noexcept {
        // 1. 用一个临时变量保存当前的指针
        T* temp = ptr_;
        
        // 2. 将内部指针置空，放弃所有权
        ptr_ = nullptr;
        
        // 3. 返回保存的指针
        return temp;
    }

    void reset(T* ptr = nullptr) noexcept {
         // 1. 用一个临时变量保存旧指针
        T* old_ptr = ptr_;
        
        // 2. 让内部指针指向新指针
        ptr_ = ptr;
        
        // 3. 如果旧指针有效，则释放它
        if (old_ptr) {
            delete old_ptr;
        }
    }

private:
    T* ptr_;  //存储管理对象
};