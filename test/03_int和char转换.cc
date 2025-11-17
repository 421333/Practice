#include <iostream>

int main(){

    int a = 65;

    char char_a = static_cast<char>(a);

    std::cout << char_a << std::endl;


    int b = 321;  // 321 的二进制是 0001 0100 0001

    char char_b = static_cast<char>(b); // char 只能存8位，高位的 0001 0100 会被截断

    std::cout << char_b << std::endl; //  char_b存的是 0100 0001，即十进制的 65，也就是 'A'


}