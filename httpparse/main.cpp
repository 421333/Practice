#include "httpparse.hpp"

// +------------------------------------------+
// |          main 函数 (用于测试)            |
// +------------------------------------------+

int main() {
    // 假设你的文件路径是这个
    const std::string filepath = "/home/wcong/code/code/practice/files/http_message.txt";
    
    // 确保测试文件存在且内容正确
    // 如果文件不存在，可以先创建一个
    std::ofstream test_file(filepath);
    if (test_file) {
        test_file << "POST /api/users HTTP/1.1\r\n";
        test_file << "Host: api.example.com\r\n";
        test_file << "Content-Type: application/json\r\n";
        test_file << "Content-Length: 27\r\n";
        test_file << "\r\n";
        test_file << "{\"name\": \"Alice\", \"age\": 30}";
        test_file.close();
    } else {
        std::cerr << "Could not create test file." << std::endl;
        return 1;
    }

    HttpParser parser;
    if (parser.parse_from_file(filepath)) {
        std::cout << "\nParsing from file successful!" << std::endl;
        parser.print_results();
    } else {
        std::cout << "\nParsing from file failed." << std::endl;
    }

    return 0;
}