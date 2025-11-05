# 跨平台 C++ Socket 时间服务 (Linux/Windows)

这是一个简单的 C++ Socket 编程示例，演示了如何构建一个跨平台（Linux 服务器 & Windows 客户端）的 TCP 时间服务。

* **`time_server.cpp`** (Linux/POSIX): 一个简单的 TCP 服务器，在端口 12345 上监听连接。当客户端连接时，会发送当前的服务器时间，然后关闭连接。
* **`time_cilent.cpp`** (Windows/Winsock): 一个 Windows 客户端，使用 Winsock API 连接到指定的服务器 IP ，接收数据，并格式化为多种人类可读的日期和时间字符串。

## 🚀 如何使用

### Linux 服务器

1.  编译并运行`time_server.cpp`：
    ```bash
    g++ time_server.cpp -o time_server
    ./time_server
    ```

2.  获取你的 Linux 机器的 IP 地址。在终端中输入 `ip addr` 并找到你的 `eth0` 或 `wlan0` 接口的 `inet` 地址。

### Windows 机器


1.  **修改服务器 IP**
    * 打开 `time_cilent.cpp` 文件。
    * 找到这一行：
        ```cpp
        const char* server_ip = "192.168.1.100"; 
        ```
    * 将 `"192.168.1.100"` 替换为**Linux 服务器的实际 IP 地址**。

2.  编译并运行
    ```bash
    g++ time_cilent.cpp -o time_client.exe -lws2_32
    ./time_client.exe
    ```


## 📜 技术细节

* **通信协议**: TCP/IP
* **端口**: 12345 (硬编码)
