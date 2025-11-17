#include <iostream>
#include <vector>

void heap_buffer_overflow() {
    std::cout << "\n--- Testing Heap Buffer Overflow ---\n";
    int* array = new int[10];
    // 错误：合法的索引是 0-9，我们访问了索引 10
    std::cout << "Accessing out of bounds: " << array[10] << std::endl; 
    delete[] array;
}

void use_after_free() {
    std::cout << "\n--- Testing Use-After-Free ---\n";
    int* ptr = new int(42);
    std::cout << "Value before delete: " << *ptr << std::endl;
    delete ptr;
    // 错误：ptr 指向的内存已经被释放，不能再访问
    std::cout << "Value after delete: " << *ptr << std::endl; 
}

void memory_leak() {
    std::cout << "\n--- Testing Memory Leak ---\n";
    // 这块内存分配后，函数结束，指针丢失，内存泄漏
    int* leaky_ptr = new int(100);
    std::cout << "Allocated a leaky integer at: " << leaky_ptr << std::endl;
}


int main() {
    heap_buffer_overflow();
    use_after_free();
    memory_leak();

    std::cout << "\n--- Demo finished ---\n";
    return 0;
}