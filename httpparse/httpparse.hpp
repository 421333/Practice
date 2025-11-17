#include <string>
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <sstream>      // For std::stringstream
#include <stdexcept>
#include <vector>
#include <algorithm>    // For std::transform
#include <cctype>       // For ::tolower

// +------------------------------------------+
// |          辅助函数 (Helper Functions)       |
// +------------------------------------------+

// 功能：去除字符串两端的空白字符 (空格, tab, \r, \n 等)
// 参数：一个 const string 引用，因为我们不修改原始字符串
// 返回：一个新的、被修剪过的字符串
std::string trim(const std::string& str) {
    const char* WHITESPACE = " \t\n\r\f\v";
    size_t first = str.find_first_not_of(WHITESPACE);
    if (std::string::npos == first) {
        // 如果字符串全是空白或为空，则返回空字符串
        return "";
    }
    size_t last = str.find_last_not_of(WHITESPACE);
    return str.substr(first, (last - first + 1));
}

// 功能：根据单个字符分隔符切分字符串
// 参数：要切分的字符串和分隔符
// 返回：一个包含所有部分的 vector
std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    if (str.empty()) {
        return tokens;
    }
    std::string current_token;
    std::stringstream ss(str);
    while (std::getline(ss, current_token, delimiter)) {
        tokens.push_back(current_token);
    }
    return tokens;
}


// +------------------------------------------+
// |          HttpParser 类定义             |
// +------------------------------------------+

class HttpParser {
public:
    // 构造函数
    HttpParser() = default;

    // 公共接口：从文件解析
    bool parse_from_file(const std::string& filepath) {
        std::ifstream ifs(filepath);
        if (!ifs.is_open()) {
            std::cerr << "Error: Failed to open file: " << filepath << std::endl;
            return false;
        }
        // 调用核心解析逻辑
        return parse_stream(ifs);
    }

    // 公共接口：从字符串解析 (方便测试)
    bool parse_from_string(const std::string& raw_request) {
        std::stringstream ss(raw_request);
        return parse_stream(ss);
    }

    // --- Getter 方法，用于获取解析结果 ---
    const std::string& get_method() const { return m_method; }
    const std::string& get_url() const { return m_url; }
    const std::string& get_version() const { return m_http_version; }
    const std::unordered_map<std::string, std::string>& get_headers() const { return m_headers; }
    const std::string& get_body() const { return m_body; }
    
    // 打印所有解析结果
    void print_results() const {
        std::cout << "\n--- PARSE RESULT ---" << std::endl;
        std::cout << "Method: " << m_method << std::endl;
        std::cout << "URL: " << m_url << std::endl;
        std::cout << "Version: " << m_http_version << std::endl;
        std::cout << "Headers:" << std::endl;
        // 使用 C++17 结构化绑定遍历 map
        for (const auto& [key, value] : m_headers) {
            std::cout << "  " << key << ": " << value << std::endl;
        }
        std::cout << "Body: \"" << m_body << "\"" << std::endl;
        std::cout << "--------------------" << std::endl;
    }

private:
    // 核心解析逻辑，接受任何输入流
    bool parse_stream(std::istream& is);

    // --- 成员变量 ---
    std::string m_method;
    std::string m_url;
    std::string m_http_version;
    std::unordered_map<std::string, std::string> m_headers;
    std::unordered_map<std::string, std::string> m_query_params; // 待实现
    std::string m_body;
};


// --- HttpParser 核心解析方法实现 ---
bool HttpParser::parse_stream(std::istream& is) {
    std::string line;

    // --- 1. 解析请求行 (Request Line) ---
    if (!std::getline(is, line)) {
        std::cerr << "Error: Request is empty or failed to read request line." << std::endl;
        return false;
    }

    std::string request_line = trim(line);
    std::vector<std::string> parts = split(request_line, ' ');

    if (parts.size() != 3) {
        std::cerr << "Error: Invalid request line format. Line: \"" << request_line << "\"" << std::endl;
        return false;
    }
    m_method = parts[0];
    m_url = parts[1];
    m_http_version = parts[2];


    // --- 2. 解析请求头 (Headers) ---
    m_headers.clear();
    while (std::getline(is, line)) {
        std::string header_line = trim(line);

        if (header_line.empty()) {
            // 遇到空行，Header 部分结束
            break;
        }

        size_t colon_pos = header_line.find(':');
        if (colon_pos != std::string::npos) {
            std::string key = trim(header_line.substr(0, colon_pos));
            std::string value = trim(header_line.substr(colon_pos + 1));
            
            // HTTP Header 的键是大小写不敏感的，统一转为小写是一种标准实践
            std::transform(key.begin(), key.end(), key.begin(), ::tolower);
            
            m_headers[key] = value;
        } else {
            std::cerr << "Warning: Malformed header line skipped: \"" << header_line << "\"" << std::endl;
        }
    }

    // --- 3. 解析请求体 (Body) ---
    // 这个方法会读取流中剩余的所有内容，适用于 Content-Length 已知或流结束的情况
    m_body.assign(std::istreambuf_iterator<char>(is),
                  std::istreambuf_iterator<char>());
    m_body = trim(m_body); // 也可以 trim 一下 body

    return true;
}


