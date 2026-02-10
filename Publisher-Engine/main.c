#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_


#include<stdio.h>
#include<winsock2.h>
#include<ws2tcpip.h>
#include<windows.h>

#include"HashMap.h"
#include"../Project1/Queue.h"
#include"Server.h"  


#define Number_Of_Workers 5 //Broj niti
#define PORT "50024"
//#define BUFFER_SIZE 2048



DWORD WINAPI CollectFromQueue(LPVOID param);

Queue gQueue; //globalni queue
SOCKET publisherSocket = INVALID_SOCKET;
SOCKET subscriberSocket = INVALID_SOCKET;
char publisherList[256] = { 0 };
struct hashMap subscriptions;

int topic_match(const char* sub, const char* real);


main() {
	printf("Hello Publisher - Enigne!");

	int n;

    HANDLE threads[Number_Of_Workers];
    int ids[Number_Of_Workers];
    initializeHashMap(&subscriptions);

    init_winsock();

    SOCKET server = create_server_socket(PORT);


    //non-blockin mode socket-a
    u_long mode = 1;
    ioctlsocket(server, FIONBIO, &mode);


    initializeQueue(&gQueue, Number_Of_Workers);

    //thread pool
    for (int i = 0; i < Number_Of_Workers; i++) {
        ids[i] = i;
        threads[i] = CreateThread(
            NULL,
            0,
            CollectFromQueue,
            &ids[i],
            0,
            NULL
        );
    }

    fd_set masterSet, readSet;
    FD_ZERO(&masterSet);
    FD_SET(server, &masterSet);

    printf("\nServer pokrenut (thread pool: %d)...\n", Number_Of_Workers);


    while (1) {
        readSet = masterSet;

        int activity = select(0, &readSet, NULL, NULL, NULL);

        if (activity == SOCKET_ERROR)
            continue;

        for (u_int i = 0; i < readSet.fd_count; i++) {
            SOCKET s = readSet.fd_array[i];

            // novi klijent
            if (s == server) {
                SOCKET client = accept(server, NULL, NULL);

                if (client != INVALID_SOCKET) {
                    ioctlsocket(client, FIONBIO, &mode);
                    FD_SET(client, &masterSet);
                    printf("Klijent uspesno povezan!\n");
                }
            }
            else {
                Message msg;

                int bytes = recv(s, msg.data, sizeof(msg.data) - 1, 0);

                if (bytes > 0) {
                    msg.data[bytes] = '\0';

                    char* line = strtok(msg.data, "\n");

                    while (line != NULL)
                    {
                        if (strncmp(line, "HELLO PUBLISHER", 15) == 0) {
                            publisherSocket = s;
                            printf("Publisher povezan!\n");
                        }
                        else if (strncmp(line, "HELLO SUBSCRIBER", 16) == 0) {
                            subscriberSocket = s;
                            printf("Subscriber povezan!\n");

                            if (strlen(publisherList) > 0) {
                                send(subscriberSocket, publisherList, strlen(publisherList), 0);
                                printf("Lista poslata novom subscriberu\n");
                            }
                        }

                        else if (s == publisherSocket) {

                            printf("Poruka od publishera: %s\n", line);

                            if (strncmp(line, "PUBLISHER", 9) == 0)
                            {
                                strcpy_s(publisherList, sizeof(publisherList), line);

                                printf("Zapamcena lista publishera: %s\n", publisherList);

                                if (subscriberSocket != INVALID_SOCKET) {
                                    send(subscriberSocket, publisherList, strlen(publisherList), 0);
                                    printf("Lista prosledjena subscriberu\n");
                                }
                            }
                            else if (strncmp(line, "DATA", 4) == 0)
                            {
                                enqueue(&gQueue, line);
                            }
                        }

                        // poruke od subscribera
                        else if (s == subscriberSocket) {
                            printf("Poruka od subscribera: %s\n", line);

                            int userId;
                            char topic[128];

                            if (sscanf(line, "SUBSCRIBE %d %127s", &userId, topic) == 2)
                            {
                                char key[16];
                                sprintf(key, "%d", userId);

                                insert_element(&subscriptions, key, topic);

                                printf("Pretplata dodata -> User %d : %s\n", userId, topic);
                            }
                        }

                        line = strtok(NULL, "\n");
                    }
                }
                else if (bytes == 0 || WSAGetLastError() == WSAECONNRESET) {
                    closesocket(s);
                    FD_CLR(s, &masterSet);

                    if (s == publisherSocket) publisherSocket = INVALID_SOCKET;
                    if (s == subscriberSocket) subscriberSocket = INVALID_SOCKET;

                    printf("Klijent diskonektovan!\n");
                }
            }
        }
    }
    
    for (int i = 0; i < Number_Of_Workers; i++) {
        CloseHandle(threads[i]);
    }
    
	return 0;
}
    
DWORD WINAPI CollectFromQueue(LPVOID param)
{
    int id = *(int*)param;
    char line[256];

    printf("Worker %d spreman\n", id);

    while (1)
    {
        dequeue(&gQueue, line);

        int publisherId;
        char topic[128];
        char value[64];

        if (sscanf(line, "DATA %d %127s %63s", &publisherId, topic, value) != 3)
            continue;

        printf("[Worker %d] Obrada: %s %s\n", id, topic, value);

        for (int b = 0; b < subscriptions.capacity; b++)
        {
            struct node* curr = subscriptions.arr[b];

            while (curr != NULL)
            {
                int userId = atoi(curr->key);
                char* subTopic = curr->value;

                if (topic_match(subTopic, topic))
                {
                    char out[256];
                    sprintf(out, "%d %s %s\n", userId, topic, value);

                    if (subscriberSocket != INVALID_SOCKET)
                        send(subscriberSocket, out, strlen(out), 0);

                    printf("[Worker %d] -> user %d : %s %s\n",
                        id, userId, topic, value);
                }

                curr = curr->next;
            }
        }
    }

    return 0;
}


int topic_match(const char* sub, const char* real)
{
    char s_signal[32], s_type[32], s_num[32];
    char r_signal[32], r_type[32], r_num[32];

    if (strcmp(sub, real) == 0) {
        return 1;
    }

    if (sscanf(sub, "%31[^.].%31[^.].%31s", s_signal, s_type, s_num) != 3)
        return 0;

    if (sscanf(real, "%31[^.].%31[^.].%31s", r_signal, r_type, r_num) != 3)
        return 0;

    if (strcmp(s_signal, r_signal) != 0)
        return 0;

    if (strcmp(s_type, "*") != 0 && strcmp(s_type, r_type) != 0)
        return 0;

    if (strcmp(s_num, r_num) != 0)
        return 0;

    return 1;
}
