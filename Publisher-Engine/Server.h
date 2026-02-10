#include <stdio.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define BUFFER_SIZE 2048

int init_winsock(void);
SOCKET create_server_socket(const char* port);

typedef struct {
    char data[BUFFER_SIZE];
} Message;