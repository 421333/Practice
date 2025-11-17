#include <mutex>
#include <condition_variable>
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class RWLock{
private:
    bool isWrite;
    int readers;
    condition_variable cond;
    mutex mtx;
public:
    RWLock():isWrite(false),readers(0){};
    void read_lock(){
        //读读共享，读写互斥，有写不允许加读，有读可以加写，但需要读者清零
        unique_lock<mutex> lock(mtx);
        while(isWrite){  
            cond.wait(lock);
        }
        readers++;
        cout << "read lock success" << endl;
    }

    void read_unlock(){
        unique_lock<mutex> lock(mtx);
        readers--;
        if(readers == 0){
            cond.notify_one();
        }
        cout << "read unlock success" << endl;
    }

    void write_lock(){
        // 读写互斥，写写互斥，有写不允许加读，有读可以加写，但需要读者清零
        unique_lock<mutex> lock(mtx);
        while(isWrite || readers > 0){
            cond.wait(lock);
        }
        isWrite = true;
        cout << "write lock success" << endl;
    }

    void write_unlock(){
        unique_lock<mutex> lock(mtx);
        isWrite = false;
        cond.notify_one();
        cout << "write unlock success" << endl;
    }
};



int main(){
    



    // unordered_map<string, FuncType> handleMap = {
    //     {"version", [](){return "1.0";} },
    // };

    // for(int i = 0; i < 5; ++i){

    // }


    // return 0;
}

