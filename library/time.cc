#include <iostream>
#include <time.h>
#include <chrono>
using namespace std;


int main(){

    // 时间秒数time_t
    time_t tt = time(nullptr);
    // 时间结构体tm
    tm* tm  = localtime(&tt);
    // 格式化tm
    char buff[64] = {0};
    strftime(buff,sizeof(buff),"%Y-%m-%d %H:%M:%S", tm);//月日小写
    cout << buff << endl;

    // @attention time.h / ctime的精度是秒，如果需要更高精度需要使用其他库
    // @attention localtime() 和 gmtime() 在多线程环境下是不安全的，因为它们内部共享一个静态的 struct tm 变量。在 Linux 下，应该使用它们的线程安全版本 localtime_r() 和 gmtime_r()。

    // time_point 
    chrono::time_point<chrono::system_clock> time_start = chrono::system_clock::now();

    // duration
    chrono::seconds duration = chrono::seconds(5);

    return 0;
}
