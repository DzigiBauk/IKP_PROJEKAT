#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#pragma comment(lib, "Ws2_32.lib")

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>

#include "Publisher_network.h"
#include "../Common/framework.h"
#include "../Project1/Queue.h"

#define Number_Of_Workers 5

Queue sendQueue;

DWORD WINAPI WorkerThread(LPVOID param);
DWORD WINAPI SenderThread(LPVOID param);
void send_publishers_list();

int showMenu();
void start();

const char* LOKACIJA[] = {"Lokacija 1", "Lokacija 2", "Lokacija 3"};

int main()
{
    printf("Dobrodosli na Publisher!\n");

    if (network_init() == -1) {
        printf("Neuspesna konekcija na Engine!\n");
        return 1;
    }

    send_identity();
    send_publishers_list();
    srand((unsigned int)time(NULL));

    int option = showMenu();
    if (option == 1)
        start();

    return 0;
}

int showMenu()
{
    int n;
    do {
        printf("Unesite:\n");
        printf("1) za pokretanje\n");
        printf("0) za izlaz\n");
        scanf("%d", &n);
        system("cls");
    } while (n < 0 || n > 1);

    return n;
}

void start()
{
    HANDLE workers[Number_Of_Workers];
    HANDLE sender;

    int ids[Number_Of_Workers];

    initializeQueue(&sendQueue, Number_Of_Workers);

    sender = CreateThread(
        NULL,
        0,
        SenderThread,
        NULL,
        0,
        NULL
    );

    for (int i = 0; i < Number_Of_Workers; i++) {
        ids[i] = i;

        workers[i] = CreateThread(
            NULL,
            0,
            WorkerThread,
            &ids[i],
            0,
            NULL
        );
    }

    WaitForMultipleObjects(Number_Of_Workers, workers, TRUE, INFINITE);

    CloseHandle(sender);

    for (int i = 0; i < Number_Of_Workers; i++)
        CloseHandle(workers[i]);
}

DWORD WINAPI WorkerThread(LPVOID param)
{
    int id = *(int*)param;

    char topic[128];
    char message[64];
    char payload[256];

    unsigned int r;

    printf("Worker %d pokrenut\n", id);


    // Pravi se payload
    while (1)
    {

        PUBLISHER2 p;
        p.num = id;

        rand_s(&r);
        p.loc = r % 10;
        /* 
        p.signal = (rand() % 2 == 0) ? STATUS : ANALOG;

        if (p.signal == STATUS)
            p.type = (rand() % 2 == 0) ? FUSE : BREAKER;
        else
            p.type = (rand() % 2 == 0) ? SEC_A : SEC_B;

        sprintf(topic, "%s.%s.%u",
            SIGNAL_STR[p.signal],
            TYPE_STR[p.type],
            p.num
        );

        if (p.signal == STATUS)
            sprintf(message, "%d", rand() % 2);
        else
            sprintf(message, "%d", rand() % 100);
        */
        
        sprintf(topic, "Lokacija.%d",
            p.loc
        );

        rand_s(&r);
        sprintf(message, "%dkW", r % 100);

        sprintf(payload, "%d %s %s", id, topic, message);

        enqueue(&sendQueue, payload);

        rand_s(&r);
        int sleepTime = 5000 + (r % 1000);
        Sleep(sleepTime);
    }

    return 0;
}

DWORD WINAPI SenderThread(LPVOID param)
{
    char payload[256];

    printf("Sender thread pokrenut\n");

    while (1)
    {
        dequeue(&sendQueue, payload);

        
        int publisherId;
        char topic[128];
        char value[64];

        sscanf(payload, "%d %s %s", &publisherId, topic, value);

        char finalPayload[256];
        sprintf(finalPayload, "%s %s", topic, value);

        publish_data(publisherId, finalPayload);
    }

    return 0;
}

void send_publishers_list()
{
    char buffer[256] = "PUBLISHER ";

    for (int i = 0; i < Number_Of_Workers; i++)
    {
        char temp[16];
        sprintf(temp, "%d", i);

        strcat(buffer, temp);

        if (i != Number_Of_Workers - 1)
            strcat(buffer, ",");
    }

    strcat(buffer, "\n");

    send(engineSocket, buffer, (int)strlen(buffer), 0);
}