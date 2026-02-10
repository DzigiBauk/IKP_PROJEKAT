#include "Server.h"


#define BUFFER_SIZE 2048


int init_winsock(void)
{
    WSADATA wsa;
    int result = WSAStartup(MAKEWORD(2, 2), &wsa); // 2.2 verzija

    if (result != 0) {
        printf("WSAStartup neuspesno: %d\n", result);
        return 0;
    }
    return 1;
}

SOCKET create_server_socket(const char* port)
{
    struct addrinfo hints = { 0 };
    struct addrinfo* result = NULL;

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE; 

    if (getaddrinfo(NULL, port, &hints, &result) != 0) {
        printf("getaddrinfo neuspesan\n");
        return INVALID_SOCKET;
    }

    SOCKET listenSocket = socket(
        result->ai_family,
        result->ai_socktype,
        result->ai_protocol
    );

    if (listenSocket == INVALID_SOCKET) {
        printf("socket neispravan\n");
        freeaddrinfo(result);
        return INVALID_SOCKET;
    }

    if (bind(listenSocket, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
        printf("neuspeo bind\n");
        closesocket(listenSocket);
        freeaddrinfo(result);
        return INVALID_SOCKET;
    }

    freeaddrinfo(result);

    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        printf("slusanje na portu neuspesno\n");
        closesocket(listenSocket);
        return INVALID_SOCKET;
    }

    return listenSocket;
}
