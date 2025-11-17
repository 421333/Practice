

#include <iostream>
int main(){

    int a = 1, b = 2, c = 3;
    // 从右向左 法则

    // 先看到的是[3] 是一个数组，数组有3个int*指针

    int *p[3] = {&a,&b,&c};
    
    p[0]++; //让这个指针指向下一个元素
    std::cout << *p[0] << std::endl;

    std::cout << typeid(p).name() << std::endl;

    
    
    int arr[3] = {4,5,6};
    std::cout << arr << std::endl;
    std::cout << typeid(arr).name() << std::endl;

    // 先看到的是（） 是一个指针，指向一个数组，数组有3个int元素
   
    int (*p2) [3] = &arr;
    std::cout << typeid(p2).name() << std::endl;

    std::cout << *p2[0] << std::endl;

    std::cout << *(p2++) << std::endl;
    
    return 0;

}