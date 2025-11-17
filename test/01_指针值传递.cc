#include <iostream>
#include <cstring>

// func 接收一个 char* 类型的指针作为参数
// 这是一个“值传递”
void func(char*& p) {
    std::cout << "--- Entering func ---" << std::endl;
    
    // 1. 在 func 内部，p 是 main 中 p 的一个副本。
    //    它存的地址值和 main 中的 p 一样，都是 nullptr。
    std::cout << "Inside func (before change), p is: " 
              << (void*)p << std::endl;

    // 2. 在堆上分配一块新内存
    p= new char[100];
    strcpy(p, "hello from func");


    std::cout << "Inside func (after change), p now points to address: " 
              << (void*)p << " with content: \"" << p << "\"" << std::endl;
    
    std::cout << "--- Exiting func ---" << std::endl;
    // 注意：q 指向的内存在这里没有被释放，造成了内存泄漏，但这有助于我们理解问题。
}

int main() {
    char* p = nullptr;

    std::cout << "Before calling func, p is: " << (void*)p << std::endl;

    // 我们把 p 的“值”（也就是 nullptr 这个地址）传递给了 func
    func(p);

    std::cout << "After calling func, p is: " << (void*)p << std::endl;

    if (p == nullptr) {
        std::cout << "Conclusion: The original pointer p in main was NOT changed." << std::endl;
    } else {
        // 这段代码永远不会被执行
        std::cout << "The original pointer p was changed to: " << p << std::endl;
        delete[] p;
    }

    return 0;
}