#ifndef MODBUS_H
#define MODBUS_H

#include <winsock2.h>

int modbus_read_registers(SOCKET sock, unsigned short trans_id, unsigned short start_addr, unsigned short quantity);

int modbus_receive_response(SOCKET sock, unsigned short *out_value);

int modbus_process_client_request(unsigned char *rx_buffer, unsigned short *holding_registers, unsigned char *tx_buffer, int *tx_length);

#endif 