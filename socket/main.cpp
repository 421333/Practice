#include "client.cpp"
#include "server.cpp"

#include <sys/wait.h> // 需要包含 waitpid 的头文件

int main() {
    // 定义服务器地址
    InetAddr server_addr("127.0.0.1", 8888);

    pid_t pid = fork(); // pid_t 是专门用来存储进程ID的类型

    // 1. fork 失败的情况
    if (pid < 0) {
        perror("fork failed");
        return 1;
    } 
    // 2. 子进程 (pid == 0)，让它成为服务器
    else if (pid == 0) { 
        try {
            TcpServer server(server_addr);
            std::cout << "[Child Process/Server] Starting server..." << std::endl;
            server.Start(); // Start() 内部是一个无限循环，所以子进程会一直留在这里
        } catch (const std::runtime_error& e) {
            std::cerr << "[Child Process/Server] Error: " << e.what() << std::endl;
            // 子进程如果出错，应该以非0状态退出
            exit(1); 
        }
        // 正常情况下，服务器的 Start() 不会返回，所以这里基本执行不到
        exit(0);
    } 
    // 3. 父进程 (pid > 0)，让它成为客户端
    else {
        // --- 关键点：给服务器一点启动时间 ---
        // fork之后，父子进程的执行顺序不确定。
        // 很可能父进程立刻就去 connect，但此时子进程（服务器）还没执行到 listen。
        // 这会导致 "Connection refused"。所以，我们让父进程稍微等一下。
        sleep(1); // 等待1秒

        try {
            std::cout << "[Parent Process/Client] Starting client..." << std::endl;
            TcpClient client(server_addr);
            client.Connect();
            client.Start(); // 开始交互，直到用户输入 exit
        } catch (const std::runtime_error& e) {
            std::cerr << "[Parent Process/Client] Error: " << e.what() << std::endl;
        }

        // --- 另一个关键点：清理子进程 ---
        // 当客户端结束后，父进程不应该直接退出，否则子进程会成为“僵尸进程”。
        // 父进程应该等待子进程结束。但在我们的例子里，服务器是无限循环的。
        // 所以我们在这里主动杀死子进程，然后等待它结束，模拟一个完整的清理流程。
        std::cout << "[Parent Process/Client] Client finished. Stopping server process..." << std::endl;
        kill(pid, SIGTERM); // 向子进程发送终止信号
        waitpid(pid, NULL, 0); // 等待子进程完全终止，回收其资源
        std::cout << "[Parent Process/Client] Server process stopped. Exiting." << std::endl;
    }

    return 0;
}