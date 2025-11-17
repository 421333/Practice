#include <utility> // for std::move
#include <atomic> // for std::atomic

// 模板化的控制块
template<typename T>
struct ControlBlock {
    std::atomic<size_t> shared_count; // 共享引用计数 (所有者数量)
    // std::atomic<size_t> weak_count;   // 弱引用计数 (观察者数量)，我们先忽略

    // 构造函数，初始化引用计数为 1
    ControlBlock() : shared_count(1) {}

    // 析构函数 (可选的调试信息)
    // ~ControlBlock() { std::cout << "ControlBlock destroyed.\n"; }
};

template<typename T>
class SharedPtr {
public:
    // --- 构造函数 ---
    explicit SharedPtr(T* ptr = nullptr) : ptr_(ptr), cb_(nullptr) {
        if (ptr_) {
            // 如果传入了有效的裸指针，就创建一个新的控制块
            cb_ = new ControlBlock<T>();
        }
    }

    // --- 析构函数 ---
    ~SharedPtr() {
        cleanup();
    }

    // --- 拷贝构造函数 ---
    SharedPtr(const SharedPtr& other) noexcept 
        : ptr_(other.ptr_), cb_(other.cb_) {
        // 如果 other 管理着一个对象 (cb_ 不为空)
        if (cb_) {
            // 增加共享引用计数
            cb_->shared_count++;
        }
    }

    // --- 拷贝赋值运算符 ---
    SharedPtr& operator=(const SharedPtr& other) noexcept {
        // 1. 处理自赋值
        if (this == &other) {
            return *this;
        }

        // 2. 先对自己当前的资源进行递减和可能的清理
        cleanup();

        // 3. 复制 other 的数据和控制块指针
        ptr_ = other.ptr_;
        cb_ = other.cb_;

        // 4. 如果 other 有效，增加新的引用计数
        if (cb_) {
            cb_->shared_count++;
        }

        return *this;
    }

    // --- 移动构造函数 ---
    SharedPtr(SharedPtr&& other) noexcept 
        : ptr_(other.ptr_), cb_(other.cb_) {
        // 移动构造函数只是“窃取”资源，不改变引用计数
        // 将 other 置空，防止它析构时释放资源
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
    }

    // --- 移动赋值运算符 ---
    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            cleanup(); // 先清理自己

            // 直接交换资源
            ptr_ = other.ptr_;
            cb_ = other.cb_;

            other.ptr_ = nullptr;
            other.cb_ = nullptr;
        }
        return *this;
    }
    
    // --- 操作符重载 ---
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }
    
    // --- 管理函数 ---
    T* get() const noexcept { return ptr_; }
    size_t use_count() const noexcept {
        return cb_ ? cb_->shared_count.load() : 0; // 使用 .load() 原子地读取
    }
    
private:
    // 核心的清理函数
    void cleanup() {
        if (!cb_) { // 如果没有控制块，说明是空的 SharedPtr，直接返回
            return;
        }

        // 原子地将引用计数减 1，并返回减之前的值
        if (cb_->shared_count.fetch_sub(1) == 1) {
            // 如果减之前的值是 1，说明我们是最后一个所有者
            delete ptr_; // 释放管理的资源
            delete cb_;  // 释放控制块
        }
        
        // 将自己的指针置空，即使资源未被释放
        ptr_ = nullptr;
        cb_ = nullptr;
    }

private:
    T* ptr_ = nullptr;
    ControlBlock<T>* cb_ = nullptr;
};