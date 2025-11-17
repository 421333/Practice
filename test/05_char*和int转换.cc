#include <iostream>

int main() {
    // 假设我们从网络接收了4个字节的数据
    char buffer[4] = {'D', 'C', 'B', 'A'}; // 对应 0x44, 0x43, 0x42, 0x41

    // 将 buffer 的首地址 (char*) 重新解释为 int*
    int* int_pointer = reinterpret_cast<int*>(buffer);
    
    // 解引用这个 int* 指针，CPU 就会从这个地址开始读取4个字节，
    // 并根据其字节序规则将它们组合成一个整数
    int result = *int_pointer;

    // 在小端机器上，内存中的 44 43 42 41 会被解释为整数 0x41424344
    std::cout << "Interpreted int value: 0x" << std::hex << result << std::endl;

    return 0;
}