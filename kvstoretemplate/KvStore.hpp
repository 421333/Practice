#include <iostream>
#include <string>
#include <fstream>      // 用于文件读写 (ifstream, ofstream)
#include <optional>     // C++17，用于 get 的返回值
#include <filesystem>   // C++17，用于处理文件路径和目录
#include <sstream>

// 使用命名空间别名，让代码更简洁
namespace fs = std::filesystem;

template<typename Key, typename Value>
class KeyValueStore {
public:
    // 构造函数：接收一个存储路径
    explicit KeyValueStore(const std::string& base_path);

    // 核心 API
    void put(const Key& key, const Value& value);
    std::optional<Value> get(const Key& key);
    bool remove(const Key& key);

private:
    // 私有成员：存储根路径
    fs::path base_path_;

    // 私有辅助函数：根据 key 生成完整的文件路径
    fs::path get_path_for_key(const Key& key) const;
};

template<typename Key, typename Value>
KeyValueStore<Key,Value>::KeyValueStore(const std::string &base_path) : base_path_(base_path)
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

template<typename Key, typename Value>
void KeyValueStore<Key,Value>::put(const Key &key, const Value &value)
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

template<typename Key, typename Value>
std::optional<Value> KeyValueStore<Key,Value>::get(const Key &key)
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
    // std::string file_content = "";
    // std::string line;
    // while(std::getline(ifs, line)){
    //     file_content += line;
    // }
    // return file_content;
    

    // --- 这是核心的反序列化逻辑 ---
    // 1. 将文件所有内容读入一个 stringstream
    std::stringstream buffer;
    buffer << ifs.rdbuf();

    // 2. 创建一个 V 类型的变量，准备接收反序列化后的值
    Value result_value;

    // 3. 从 stringstream 中使用 >> 操作符提取数据到 result_value
    buffer >> result_value;

    // 4. 检查转换是否成功
    // buffer.fail() 会在无法转换时（如试图把 "hello" 转成 int）为 true
    // !buffer.eof() 检查转换后 buffer 是否还有剩余的非空白字符，
    // 这有助于处理格式错误，比如文件内容是 "123 abc" 但我们只想读一个 int
    if (buffer.fail()) {
        std::cerr << "Warning: Failed to deserialize value from file: " << file_path.string() << std::endl;
        return std::nullopt;
    }
    
    // 检查是否有尾随字符
    std::string remaining;
    buffer >> remaining;
    if (!remaining.empty()) {
        std::cerr << "Warning: Trailing characters found during deserialization from file: " << file_path.string() << std::endl;
        return std::nullopt;
    }

    // 5. 如果一切顺利，返回包含值的 optional
    return result_value;
}

template<typename Key, typename Value>
bool KeyValueStore<Key,Value>::remove(const Key &key)
{
    fs::path file_path = get_path_for_key(key);
    return fs::remove(file_path);
}

template<typename Key, typename Value>
fs::path KeyValueStore<Key, Value>::get_path_for_key(const Key &key) const
{
    std::stringstream ss;
    ss << key;
    fs::path file_path = base_path_ /(ss.str() + ".kv");
    return file_path;
}
