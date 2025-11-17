#include <iostream>

int main() {
    // 场景1：将整数当作地址
    // 这是一个示例，0x12345678 可能不是一个有效地址，直接解引用会导致段错误
    long address_as_int = 0x12345678; // 用 long 避免 32 位 int 存不下 64 位地址
    char* memory_pointer = reinterpret_cast<char*>(address_as_int);

    // 场景2：检查 int 的字节表示
    int number = 0x41424344; // 假设 ASCII: 'A'=0x41, 'B'=0x42, ...
    
    // &number 是一个 int* 指针，指向 number 所在的内存
    // reinterpret_cast 将其“重新解释”为一个 char* 指针
    // 这意味着我们可以像访问 char 数组一样，逐字节地访问这个 int
    char* byte_pointer = reinterpret_cast<char*>(&number);

    std::cout << "Inspecting bytes of int 0x" << std::hex << number << std::endl;
    // 在小端机器 (Little-Endian, e.g., x86) 上
    std::cout << "Byte 0: " << byte_pointer[0] << std::endl; // 输出 D (0x44)
    std::cout << "Byte 1: " << byte_pointer[1] << std::endl; // 输出 C (0x43)
    std::cout << "Byte 2: " << byte_pointer[2] << std::endl; // 输出 B (0x42)
    std::cout << "Byte 3: " << byte_pointer[3] << std::endl; // 输出 A (0x41)

    return 0;
}