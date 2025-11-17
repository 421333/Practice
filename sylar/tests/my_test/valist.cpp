


#include <iostream>
#include <cstdarg>
#include <string>


void printInfo(int count, ...){  //函数的参数列表必须至少包含一个固定的参数，后面跟三个点 ...，表示可变参数的开始。
    va_list ap;  //可变参数的游标

    //使用va_start宏来初始化va_list变量, 你需要告诉它最后一个固定参数的名字，它会从这个参数之后开始寻找可变参数。
    va_start(ap, count); 

    //使用 va_arg 宏来逐个获取参数。你必须自己决定要读取多少个参数以及每个参数的类型。这通常通过一个固定的参数（如数量）或一个格式化字符串来控制。
    //va_arg 每调用一次，内部的“游标”就会自动移动到下一个参数。
    while (count--) {
        std::cout << va_arg(ap, int) << " ";
    }
    std::cout << std::endl;

    //清理 va_list: 在函数返回之前，必须调用 va_end 宏来清理你初始化的 va_list 变量，以释放可能占用的资源。
    va_end(ap); 

}





// 一个简单的日志函数，支持 %d (int), %f (double), %s (const char*)
void simple_log(const char* format, ...) {
    // 1. 声明 va_list
    va_list args;

    // 2. 初始化 va_list
    va_start(args, format);

    // 3. 循环解析格式字符串并访问参数
    for (const char* p = format; *p != '\0'; ++p) {
        if (*p != '%') {
            // 如果不是 '%', 直接打印字符
            std::cout << *p;
            continue;
        }

        // 如果是 '%', 查看下一个字符来决定类型
        switch (*(++p)) {
            case 'd': { // 整数
                int i = va_arg(args, int);
                std::cout << i;
                break;
            }
            case 'f': { // 浮点数 (注意：float 会被提升为 double)
                double d = va_arg(args, double);
                std::cout << d;
                break;
            }
            case 's': { // C 风格字符串
                const char* s = va_arg(args, const char*);
                std::cout << s;
                break;
            }
            default: // 其他情况直接打印
                std::cout << *p;
                break;
        }
    }

    // 4. 清理
    va_end(args);
    
    std::cout << std::endl;
}


int main(){
    printInfo(5, 1,2,3,4,5);


    int user_id = 101;
    double score = 95.5;
    const char* user_name = "Alice";

    simple_log("Log Message: User '%s' (ID: %d) scored %f points.", user_name, user_id, score);
    simple_log("Processing item number %d.", 42);

    return 0;
}