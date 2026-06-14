#include <stdio.h>
#include <winsock2.h>
#include "modbus.h" 

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(1502);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("failed\n");
        return 1;
    }

    printf("Connected. Starting test\n");

    int success_count = 0;
    int error_count = 0;

    for (int i = 1; i <= 1000; i++) {
        
        if (modbus_read_registers(sock, i, 0, 1) == 0) {
            unsigned short val = 0;
            int res = modbus_receive_response(sock, &val);
            
            if (res == 0) {
                success_count++;
            } else {
                error_count++;
            }
        } else {
            error_count++;
        }

        if (i % 100 == 0) {
            printf("%d/1000 requests sent\n", i);
        }
    }

    printf("Total requests: 1000\n");
    printf("Successful responses: %d\n", success_count);
    printf("Failed responses: %d\n", error_count);

    closesocket(sock);
    WSACleanup();
    return 0;
}