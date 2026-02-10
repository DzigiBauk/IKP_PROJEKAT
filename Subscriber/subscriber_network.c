#include "subscriber_network.h"

static SOCKET engineSocket = INVALID_SOCKET;
static HANDLE recvThread = NULL;

int network_init() {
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

    return 0;
}

int send_to_engine(const char* buffer, int size) {
    if (engineSocket == INVALID_SOCKET)
        return -1;

    return send(engineSocket, buffer, size, 0);
}

DWORD WINAPI receive_thread(LPVOID param)
{
    char buffer[512];

    while (1)
    {
        int received = recv(engineSocket, buffer, sizeof(buffer) - 1, 0);
        if (received <= 0)
            break;

        buffer[received] = '\0';

        int userId;
        char topic[128];
        char value[64];

        if (sscanf(buffer, "%d %127s %63s", &userId, topic, value) == 3)
        {
            print_notification(userId, topic, value);
        }
    }

    return 0;
}


int request_publishers_list() {
    char buffer[256];
    send_to_engine(CMD_GET_PUBLISHERS, strlen(CMD_GET_PUBLISHERS));

    int received = recv(engineSocket, buffer, sizeof(buffer) - 1, 0);
    if (received <= 0)
        return -1;

    buffer[received] = '\0';

    int pubs[MAX_PUBS];
    int count = 0;

    char* token = strtok(buffer + strlen("PUBLISHERS:"), ",");
    while (token && count < MAX_PUBS) {
        pubs[count++] = atoi(token);
        token = strtok(NULL, ",");
    }

    print_publishers_list(pubs, count);
    return count;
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

    const char* msg = "HELLO SUBSCRIBER\n";

    return send(engineSocket, msg, (int)strlen(msg), 0);
}

