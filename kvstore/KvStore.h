#include <iostream>
#include <string>
#include <fstream>      // 用于文件读写 (ifstream, ofstream)
#include <optional>     // C++17，用于 get 的返回值
#include <filesystem>   // C++17，用于处理文件路径和目录

// 使用命名空间别名，让代码更简洁
namespace fs = std::filesystem;


class KeyValueStore {
public:
    // 构造函数：接收一个存储路径
    explicit KeyValueStore(const std::string& base_path);

    // 核心 API
    void put(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key);
    bool remove(const std::string& key);

private:
    // 私有成员：存储根路径
    fs::path base_path_;

    // 私有辅助函数：根据 key 生成完整的文件路径
    fs::path get_path_for_key(const std::string& key) const;
};