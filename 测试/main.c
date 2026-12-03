#include <stdio.h>
#include <string.h>
#include <unistd.h>
//#include <arpa/inet.h>
//#include <netdb.h>

int main() {
    int sock = 0;
    struct sockaddr_in server_addr;
    struct hostent *host;
    char buffer[1024] = {0};

    const char *HOST = "3.tcp.cpolar.top";
    int PORT = 11133;

    // 域名解析
    host = gethostbyname(HOST);
    if (host == NULL) {
        printf("DNS resolve failed.\n");
        return -1;
    }

    // 创建 socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Socket creation failed.\n");
        return -1;
    }

    // 填写服务器地址信息
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    memcpy(&server_addr.sin_addr, host->h_addr, host->h_length);

    // 连接服务器
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection failed.\n");
        return -1;
    }

    printf("Connected to server.\n");

    // 发送消息
    const char *msg = "Hello from Python client! My name is <chenlei>, my student id is <0244038>";
    send(sock, msg, strlen(msg), 0);

    // 接收消息
    int valread = recv(sock, buffer, sizeof(buffer), 0);
    if (valread > 0) {
        printf("Server says: %s\n", buffer);
    }

    // 关闭 socket
    close(sock);

    return 0;
}

