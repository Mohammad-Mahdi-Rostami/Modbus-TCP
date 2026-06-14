#include <stdio.h>
#include <string.h>
#include "modbus.h" 

int modbus_read_registers(SOCKET sock, unsigned short trans_id, unsigned short start_addr, unsigned short quantity) {
    unsigned char req[12];
    
    req[0] = trans_id >> 8;     
    req[1] = trans_id & 0xFF;   
    req[2] = 0; 
    req[3] = 0;              
    req[4] = 0;              
    req[5] = 6;      
    req[6] = 1; 
    //pdu
    req[7] = 3; 
    req[8] = start_addr >> 8;   
    req[9] = start_addr & 0xFF; 
    req[10] = quantity >> 8;    
    req[11] = quantity & 0xFF;  

    int sent = send(sock, (char*)req, 12, 0);
    if (sent == 12) return 0; 
    
    return -1; 
}

int modbus_receive_response(SOCKET sock, unsigned short *out_value) {
    unsigned char buf[256];
    memset(buf, 0, sizeof(buf));

    int recvd = 0;
    int target = 256; 

    while (1) {
        int bytes = recv(sock, (char*)(buf + recvd), sizeof(buf) - recvd, 0);
        if (bytes <= 0) return -1; 
        
        recvd += bytes;

        if (recvd >= 6) {
            int rem = (buf[4] << 8) | buf[5];
            target = 6 + rem; 
        }

        if (recvd >= target && target != 256) {
            break; 
        }
    }

    if (buf[7] & 0x80) { 
        return buf[8];
    }

    *out_value = (buf[9] << 8) | buf[10];
    return 0; 
}

int modbus_process_client_request(unsigned char *rx_buffer, unsigned short *holding_registers, unsigned char *tx_buffer, int *tx_length) {
    unsigned short req_addr = (rx_buffer[8] << 8) | rx_buffer[9];

    if (req_addr >= 100) {
        tx_buffer[0] = rx_buffer[0];
        tx_buffer[1] = rx_buffer[1];
        tx_buffer[2] = 0;
        tx_buffer[3] = 0;
        tx_buffer[4] = 0;
        tx_buffer[5] = 3;
        tx_buffer[6] = rx_buffer[6];
        tx_buffer[7] = rx_buffer[7] | 0x80; 
        tx_buffer[8] = 0x02; 
        *tx_length = 9;
        return -1; 
    } else {
        tx_buffer[0] = rx_buffer[0];
        tx_buffer[1] = rx_buffer[1];
        tx_buffer[2] = 0;
        tx_buffer[3] = 0;
        tx_buffer[4] = 0;
        tx_buffer[5] = 5;
        tx_buffer[6] = rx_buffer[6];
        tx_buffer[7] = rx_buffer[7];
        tx_buffer[8] = 0x02; 

        unsigned short data = holding_registers[req_addr];
        tx_buffer[9] = data >> 8;
        tx_buffer[10] = data & 0xFF;
        *tx_length = 11;
        return 0; 
    }
}