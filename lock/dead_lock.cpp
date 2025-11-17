#include <ratio>
#include <thread>
#include <mutex>
#include <iostream>


int main(){
    std::mutex mtx1;
    std::mutex mtx2;

    std::thread t1([&](){
        std::cout <<"try lock mtx1" << std::endl;
        mtx1.lock();
        std::cout <<"lock mtx1 success" << std::endl;

        std::this_thread::sleep_for(std::chrono::duration<int,std::milli>(1000));

        std::cout <<"try lock mtx2" << std::endl;
        mtx2.lock();
        std::cout <<"lock mtx2 success" << std::endl;

        mtx1.unlock();
        mtx2.unlock();

    });

    std::thread t2([&](){
        std::cout <<"try lock mtx2" << std::endl;
        mtx2.lock();
        std::cout <<"lock mtx2 success" << std::endl;

        std::this_thread::sleep_for(std::chrono::duration<int>(1));


        std::cout <<"try lock mtx1" << std::endl;
        mtx1.lock();
        std::cout <<"lock mtx1 success" << std::endl;

        mtx2.unlock();
        mtx1.unlock();

    });

    t1.join();
    t2.join();
    
}