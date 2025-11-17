#include <thread>
#include <iostream>

using namespace std;


int main(){
    int num = 100;
    thread t([&](){
        cout << "1: " << num << endl;
        num -= 10;
        cout << "2: " << num << endl;

    });

    thread t2([&](){
        cout <<"3: " <<  num << endl;
        num -= 20;
        cout << "4: " << num << endl;
    });
    
    t.join();
    t2.join();
    
    cout <<"5: " <<  num << endl;

    return 0;
}
