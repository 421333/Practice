#include "KvStore.h"

KeyValueStore::KeyValueStore(const std::string &base_path) : base_path_(base_path)
{
    if(!fs::exists(base_path_)){
        std::cout << "Path " << base_path_ << " does not exist. Creating it..." << std::endl;
        if(!fs::create_directories(base_path_)){
            throw std::runtime_error("Failed to create directory:" + base_path);
        }
    }else if(!fs::is_directory(base_path_)){
        throw std::runtime_error("Path exists but not a directory:" + base_path);
    }
}

void KeyValueStore::put(const std::string &key, const std::string &value)
{
    fs::path file_path = get_path_for_key(key);
    // std::ofstream 会在对象创建时尝试打开文件。如果文件不存在，它会创建文件。
    // 如果文件已存在，默认会清空文件内容。
    std::ofstream ofs(file_path);
    if(!ofs.is_open()){
        std::cerr << "Error: Failed to open file for writing" << std::endl;
        return;
    }
    ofs << value;

    // 5. 文件流对象 outfile 在离开作用域时，其析构函数会自动关闭文件。
}

std::optional<std::string> KeyValueStore::get(const std::string &key)
{
    fs::path file_path = get_path_for_key(key);
    if(!fs::exists(file_path)){
        return std::nullopt;  //返回空的optional
    }
    std::ifstream ifs(file_path);
    if(!ifs.is_open()){
        std::cerr << "Error: Failed to open file for reading" << std::endl;
        return std::nullopt;
    }
    std::string file_content = "";
    std::string line;
    while(std::getline(ifs, line)){
        file_content += line;
    }
    return file_content;
}

bool KeyValueStore::remove(const std::string &key)
{
    fs::path file_path = get_path_for_key(key);
    return fs::remove(file_path);
}

fs::path KeyValueStore::get_path_for_key(const std::string &key) const
{
    fs::path file_path = base_path_ /(key + ".kv"); //这是什么骚操作？？
    return file_path;
}
