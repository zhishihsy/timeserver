#include <winsock2.h>  // Windows Socket API
#include <ws2tcpip.h>  // inet_pton 等函数

#include <cstring>
#include <ctime>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")  // 链接 Winsock 库

#define PORT 12345

void display_timestamp(time_t timestamp) {
  SetConsoleOutputCP(65001);  // UTF-8 编码
  struct tm timeinfo;
  localtime_s(&timeinfo, &timestamp);  // Windows 使用 localtime_s（更安全）
  char buffer[200];

  std::cout << "\n========== 服务器时间 ==========" << std::endl;
  std::cout << "原始时间戳: " << timestamp << std::endl;
  std::cout << "================================" << std::endl;

  // 各种格式
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  std::cout << "1. 标准格式: " << buffer << std::endl;

  strftime(buffer, sizeof(buffer), "%A, %B %d, %Y", &timeinfo);
  std::cout << "2. 完整日期: " << buffer << std::endl;

  strftime(buffer, sizeof(buffer), "%I:%M:%S %p", &timeinfo);
  std::cout << "3. 12小时制: " << buffer << std::endl;

  strftime(buffer, sizeof(buffer), "%c", &timeinfo);
  std::cout << "4. 本地格式: " << buffer << std::endl;

  // 相对时间
  time_t now = time(0);
  long long diff = now - timestamp;
  std::cout << "5. 传输延迟: " << diff << " 秒" << std::endl;

  std::cout << "================================\n" << std::endl;
}

int main() {
  SetConsoleOutputCP(65001);  // UTF-8 编码

  // 初始化 Winsock（Windows 特有）
  WSADATA wsaData;
  int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
  if (result != 0) {
    std::cerr << "WSAStartup 失败: " << result << std::endl;
    return 1;
  }
  std::cout << "Winsock 初始化成功" << std::endl;

  // 创建 socket
  SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (sock == INVALID_SOCKET) {
    std::cerr << "Socket 创建失败: " << WSAGetLastError() << std::endl;
    WSACleanup();
    return 1;
  }
  std::cout << "Socket 创建成功" << std::endl;

  // 设置服务器地址
  sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);

  // 连接到服务器（修改这里的 IP 地址为你的 Linux 服务器 IP）
  const char* server_ip = "192.168.1.100";  // 如果是远程服务器，改为实际 IP
  // 例如: const char* server_ip = "192.168.1.100";

  if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
    std::cerr << "无效的地址" << std::endl;
    closesocket(sock);
    WSACleanup();
    return 1;
  }

  // 连接服务器
  std::cout << "正在连接到 " << server_ip << ":" << PORT << "..." << std::endl;
  if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) ==
      SOCKET_ERROR) {
    std::cerr << "连接失败: " << WSAGetLastError() << std::endl;
    closesocket(sock);
    WSACleanup();
    return 1;
  }
  std::cout << "已连接到服务器" << std::endl;

  // 接收时间戳（二进制）
  time_t timestamp;
  int n = recv(sock, (char*)&timestamp, sizeof(timestamp), 0);

  if (n == SOCKET_ERROR) {
    std::cerr << "接收失败: " << WSAGetLastError() << std::endl;
    closesocket(sock);
    WSACleanup();
    return 1;
  }

  if (n == 0) {
    std::cout << "服务器关闭了连接" << std::endl;
    closesocket(sock);
    WSACleanup();
    return 0;
  }

  std::cout << "接收到 " << n << " 字节数据" << std::endl;

  // 显示
  display_timestamp(timestamp);

  // 关闭 socket
  closesocket(sock);  // Windows 使用 closesocket

  // 清理 Winsock
  WSACleanup();

  std::cout << "连接已关闭" << std::endl;

  return 0;
}