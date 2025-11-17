#include <thread>
#include <iostream>
#include <mutex>
using namespace std;

int main(){
    int counter = 0;
    mutex mtx;
    
    thread t([&](){
        while (true) {
            std::lock_guard<std::mutex> guard(mtx); // 进入作用域时自动上锁
            if (counter >= 100) {
                break; // 条件满足，退出循环
            }
            counter++;
            cout << this_thread::get_id() << " " << counter << endl;
        } // guard 在这里离开作用域，自动解锁
    });

    thread t2([&](){
        while (true) {
            std::lock_guard<std::mutex> guard(mtx); // 进入作用域时自动上锁
            if (counter >= 100) {
                break; // 条件满足，退出循环
            }
            counter++;
            cout << this_thread::get_id() << " " << counter << endl;
        } // guard 在这里离开作用域，自动解锁
    });

    t.join();
    t2.join();

    cout << counter << endl;

    return 0;

}