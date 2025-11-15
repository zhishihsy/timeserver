#include <netinet/in.h>  // sockaddr_in 结构体
#include <sys/socket.h>  // 核心 socket 函数
#include <unistd.h>      // 用于 close

#include <cerrno>   // 用于 errno 和 strerror
#include <cstring>  // 用于 memset
#include <ctime>    // 用于 time 和 ctime
#include <iostream>
#include <string>

#define PORT 12345

int main() {
  // 创建服务器 socket (文件描述符)
  // AF_INET = IPv4, SOCK_STREAM = TCP, 0 = 默认协议
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    std::cerr << "Socket 创建失败: " << strerror(errno) << std::endl;
    return 1;
  }

  // 设置地址结构体
  sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));  // 清零结构体
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;  // 监听所有可用的网络接口
  server_addr.sin_port =
      htons(PORT);  // 转换为网络字节序 (Host TO Network Short)

  // 绑定 socket 到地址和端口
  if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) <
      0) {
    std::cerr << "Bind 失败: " << strerror(errno) << std::endl;
    close(server_fd);
    return 1;
  }

  // 监听连接
  if (listen(server_fd, 5) < 0) {  // 5 是等待队列的最大长度
    std::cerr << "Listen 失败: " << strerror(errno) << std::endl;
    close(server_fd);
    return 1;
  }

  std::cout << "服务器正在监听端口 " << PORT << "..." << std::endl;

  while (true) {
    // 接受客户端连接
    sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd =
        accept(server_fd, (struct sockaddr*)&client_addr, &client_len);

    if (client_fd < 0) {
      std::cerr << "Accept 失败: " << strerror(errno) << std::endl;
      continue;  // 继续等待下一个连接
    }

    std::cout << "客户端已连接。" << std::endl;

    // 发送时间戳
    time_t now = time(0);
    send(client_fd, &now, sizeof(now), 0);

    // 关闭与该客户端的连接
    close(client_fd);
    std::cout << "已发送时间戳，连接关闭。" << std::endl;
  }

  // (理论上) 关闭服务器 socket
  close(server_fd);
  return 0;
}
