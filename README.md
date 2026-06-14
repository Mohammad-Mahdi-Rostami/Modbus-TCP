# Modbus TCP Client and Server in C

A from-scratch, modular implementation of the Modbus TCP protocol using Windows Sockets (Winsock). 

This project was built to deeply understand network programming, protocol serialization, and system architecture. Instead of relying on third-party libraries, I implemented the entire Modbus stack (MBAP header and PDU) manually in C. The focus is on industrial-grade reliability, memory safety, and performance under pressure.

## Key Features

* **Pure C Implementation:** No external Modbus libraries used. Every byte of the request and response frames is manually constructed and parsed.
* **Multithreaded Server:** The server uses Windows Threads to handle multiple client connections simultaneously without blocking the main execution loop.
* **Robust TCP Stream Reassembly:** TCP is a stream-oriented protocol, meaning packets can arrive fragmented. The client dynamically reads the MBAP header length field to ensure entire frames are received before processing, preventing crashes on partial data.
* **Exception Handling:** Fully supports Modbus Exception responses (e.g., Exception 0x02 for Illegal Data Address).
* **Stress-Tested:** Includes a custom packet-injector client (`stress_client.c`) that blasts the server with high-frequency requests. The server successfully processes 1000+ continuous requests with zero packet loss and optimized I/O handling.

## File Structure

The codebase is highly modular, cleanly separating network I/O from protocol logic:

* `modbus.h` / `modbus.c`: The core protocol engine. Handles all byte-level framing, length calculations, and exception generation.
* `main_server.c`: The multithreaded server daemon listening on port 1502.
* `main_client.c`: An interactive CLI tool for sending standard Modbus requests and reading sensor data.
* `stress_client.c`: A benchmark tool used to validate server stability and memory management under heavy load.

## How to Compile and Run

Make sure you have GCC installed. Open your terminal in the project directory.

**1. Run the Server:**
```bash
gcc main_server.c modbus.c -o server.exe -lws2_32
.\server.exe
```
گگ
**2. Run the Interactive Client::**
```bash
gcc main_client.c modbus.c -o client.exe -lws2_32
.\client.exe
```

**3. Run the Stress Test:**
```bash
gcc stress_client.c modbus.c -o stress.exe -lws2_32
.\stress.exe
```

