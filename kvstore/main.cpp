#include "KvStore.h"
#include <string>
#include <iostream>
int main(){
    KeyValueStore store("/home/wcong/code/code/practice/files");
    store.put("test","this is a test msg");
    std::string content = store.get("test").value();
    std::cout << content << std::endl;
    // store.remove("test");

    return 0;
}