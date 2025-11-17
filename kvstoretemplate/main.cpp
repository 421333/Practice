#include "KvStore.hpp"
#include <string>
#include <iostream>
int main(){
    // KeyValueStore store("/home/wcong/code/code/practice/files");
    // store.put("test","this is a test msg");
    // std::string content = store.get("test").value();
    // std::cout << content << std::endl;
    // store.remove("test");


    try {
        KeyValueStore<std::string, std::string> str_store("/home/wcong/code/code/practice/files/kv_store_str");
        str_store.put("user:1", "Alice");
        if (auto val = str_store.get("user:1")) {
            std::cout << "Got user:1 -> " << *val << std::endl;
        }

        KeyValueStore<int, double> num_store("/home/wcong/code/code/practice/files/kv_store_num");
        num_store.put(42, 3.14159);
        if (auto val = num_store.get(42)) {
            std::cout << "Got 42 -> " << *val << std::endl;
        }
        
        num_store.remove(42);
        if (!num_store.get(42)) {
            std::cout << "Successfully removed key 42." << std::endl;
        }
        
        // 测试错误的反序列化
        KeyValueStore<int, int> int_store("/home/wcong/code/code/practice/files/kv_store_int_err");
        // 手动创建一个内容不是整数的文件
        {
            std::ofstream err_file("/home/wcong/code/code/practice/files/kv_store_int_err/1.kv");
            err_file << "not a number";
        }
        if(!int_store.get(1)){
            std::cout << "Correctly failed to get value for key 1." << std::endl;
        }


    } catch (const std::exception& e) {
        std::cerr << "An unhandled error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}