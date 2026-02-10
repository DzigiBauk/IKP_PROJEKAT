#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#include "publisher_network.h"

#include <stdio.h>
#include <string.h>
#include <ws2tcpip.h>
#include <windows.h>

#define ENGINE_IP "127.0.0.1"
#define ENGINE_PORT 50024

 SOCKET engineSocket = INVALID_SOCKET;


int network_init()
{
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return -1;
    }

    engineSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (engineSocket == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return -1;
    }

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(ENGINE_PORT);
    inet_pton(AF_INET, ENGINE_IP, &serverAddr.sin_addr);

    if (connect(engineSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Connect failed\n");
        closesocket(engineSocket);
        WSACleanup();
        return -1;
    }

    printf("Publisher connected to Engine!\n");
    return 0;
}

int send_publisher_id(int publisherId)
{
    if (engineSocket == INVALID_SOCKET)
        return -1;

    char buffer[64];
    sprintf(buffer, "PUBLISHER %d\n", publisherId);

    return send(engineSocket, buffer, (int)strlen(buffer), 0);
}

int publish_data(int publisherId, const char* payload)
{
    if (engineSocket == INVALID_SOCKET)
        return -1;

    char buffer[256];
    sprintf(buffer, "DATA %d %s\n", publisherId, payload);

    return send(engineSocket, buffer, (int)strlen(buffer), 0);
}

void network_cleanup()
{
    if (engineSocket != INVALID_SOCKET) {
        closesocket(engineSocket);
        engineSocket = INVALID_SOCKET;
    }

    WSACleanup();
}

int send_identity()
{
    if (engineSocket == INVALID_SOCKET)
        return -1;

    const char* msg = "HELLO PUBLISHER\n";

    return send(engineSocket, msg, (int)strlen(msg), 0);
}

