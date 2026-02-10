#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#include<stdio.h>
#include<winsock2.h>
#include<ws2tcpip.h>
#include<windows.h>

#include "subscriber_console.h"
#include "subscriber_network.h"
#include "subscriber_user.h"


#define Number_Of_Users 5 //Broj niti

int users;
int publishers;

int showMenu();
void AutomaticTesting();
void ManualTesting();
int is_valid_topic(const char* topic);
DWORD WINAPI CollectFromQueue(LPVOID param);

int main() {

	printf("===== Subscriber =====");
	network_init()==-1?printf("\nProblem prilikom povezivanja!\n"):printf("\nUspostavljena veza!\n");
	send_identity();
	console_init();

	
	int option = showMenu();
	switch (option)
	{
	case 0:
		exit(0);
		break;
	case 1:
		ManualTesting();
		break;
	case 2:
		AutomaticTesting();
		break;
	default:
		break;
	}
	
	HANDLE recvThread = CreateThread(
		NULL,
		0,
		receive_thread,
		NULL,
		0,
		NULL
	);

	if (recvThread == NULL) {
		getchar();
		return 1;
	}
	WaitForSingleObject(recvThread, INFINITE);
	return 0;
}

int showMenu() {
	int n;
	do {
		printf("Unesite:\n");
		printf("1) Za manuelno testiranje\n");
		printf("2) Za automatsko testiranje\n");
		printf("0) Za izlaz\n");
		scanf("%d", &n);
		system("cls");
	}
	while (n < 0 || n>2);
	return n;
}

void AutomaticTesting()
{
	users = Number_Of_Users;
	create_users(users);
	publishers = request_publishers_list();

	if (publishers < 3) {
		printf("Nema dovoljno publishera za automatsko testiranje!\n");
		return;
	}

	char topic[64];
	char buffer[128];

	for (int u = 0; u < users; u++)
	{
		int userId = u;

		for (int i = 0; i < 4; i++) {
			snprintf(topic, sizeof(topic),
				"Lokacija.%d",
				i);
			subscribe_user(userId, topic);

			snprintf(buffer, sizeof(buffer),
				"SUBSCRIBE %d %s\n", userId, topic);
			send_to_engine(buffer, strlen(buffer));
		}
	}

	printf("\n[AutoTest] Pretplate su zavrsene, cekam poruke...\n");
}



void ManualTesting()
{
	printf("Manual Testing!\n");

	printf("Unesite broj usera: ");
	scanf("%d", &users);

	create_users(users);

	printf("\nDostupni Publisheri:\n");
	publishers = request_publishers_list();

	for (int i = 0; i < users; i++)
	{
		char topic[64];

		while (1)
		{
			printf("\nUnesite topic ili 'exit' za sledeceg usera: ");
			scanf("%63s", topic);

			if (strcmp(topic, "exit") == 0)
				break;

			subscribe_user(i, topic);

			char buffer[128];
			snprintf(buffer, sizeof(buffer),
				"SUBSCRIBE %d %s\n", i, topic);

			send_to_engine(buffer, strlen(buffer));
		}
		printf("\nPocitanjem da primam poruke:\n");
	}
}