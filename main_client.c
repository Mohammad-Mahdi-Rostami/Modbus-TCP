#include <stdio.h>
#include <winsock2.h>
#include "modbus.h"

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(1502);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        printf("Connection failed!\n");
        return 1;
    }

    printf("Connected. Ready to read registers.\n");

    int reg_addr;
    int t_id = 1;

    while (1)
    {
        printf("\nEnter register address (-1 to quit): ");
        scanf("%d", &reg_addr);

        if (reg_addr == -1)
        {
            break;
        }

        if (modbus_read_registers(sock, t_id, reg_addr, 1) == 0)
        {
            unsigned short val = 0;
            int res = modbus_receive_response(sock, &val);

            if (res == 0)
            {
                printf("[Ticket %d] Success: Reg %d = %d\n", t_id, reg_addr, val);
            }
            else if (res > 0)
            {
                printf("[Ticket %d] Error: Exception code %d\n", t_id, res);
            }
            else
            {
                printf("Network error / disconnected.\n");
                break;
            }
        }
        else
        {
            printf("Send failed.\n");
            break;
        }
        t_id++;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}