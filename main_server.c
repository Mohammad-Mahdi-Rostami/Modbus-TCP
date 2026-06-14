#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include "modbus.h"

unsigned short holding_registers[100];

DWORD WINAPI ClientHandler(LPVOID lpParam)
{
    SOCKET client_socket = *(SOCKET *)lpParam;
    free(lpParam);

    printf("(Thread %lu) Client connected.\n", GetCurrentThreadId());

    while (1)
    {
        unsigned char rx_buf[256];
        memset(rx_buf, 0, sizeof(rx_buf));

        int recvd = 0;
        int target = 12;

        while (recvd < target)
        {
            int bytes = recv(client_socket, (char *)(rx_buf + recvd), sizeof(rx_buf) - recvd, 0);
            if (bytes <= 0)
                break;
            recvd += bytes;
        }

        if (recvd < target)
            break;

        unsigned char tx_buf[256];
        int tx_length = 0;

        int status = modbus_process_client_request(rx_buf, holding_registers, tx_buf, &tx_length);

        if (status == -1)
        {
            printf("(Thread %lu) Sent Exception 0x02.\n", GetCurrentThreadId());
        }

        send(client_socket, (char *)tx_buf, tx_length, 0);
    }

    printf("(Thread %lu) Client disconnected.\n", GetCurrentThreadId());
    closesocket(client_socket);
    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(1502);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *)&server, sizeof(server));
    listen(server_socket, 5);

    memset(holding_registers, 0, sizeof(holding_registers));
    holding_registers[0] = 5000;
    holding_registers[1] = 1200;

    printf("Server running on portNumber 1502...\n");

    while (1)
    {
        struct sockaddr_in client_addr;
        int size = sizeof(client_addr);
        SOCKET new_client = accept(server_socket, (struct sockaddr *)&client_addr, &size);

        if (new_client != INVALID_SOCKET)
        {
            SOCKET *client_ptr = malloc(sizeof(SOCKET));
            *client_ptr = new_client;
            HANDLE thread = CreateThread(NULL, 0, ClientHandler, client_ptr, 0, NULL);
            if (thread)
                CloseHandle(thread);
        }
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}