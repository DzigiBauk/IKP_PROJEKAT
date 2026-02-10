#include "subscriber_console.h"

static CRITICAL_SECTION consoleLock;

//Ovo je korisceno da ne bi doslo do utrkivanja ispisa u terminalu
void console_init() {
	InitializeCriticalSection(&consoleLock);
}

void print_publishers_list(int* pubs, int count) {
	printf("Dostupni Publisheri: ");
	for (int i = 0; i < count; i++) {
		printf("%d ", pubs[i]);
	}
	printf("\n\n");

}

void print_subscription(int userId, const char* topic)
{
	EnterCriticalSection(&consoleLock);

	printf("User %d se prijavio na topic: %s\n", userId, topic);

	LeaveCriticalSection(&consoleLock);
}


void print_notification(int userId, const char* topic, const char* value)
{
	EnterCriticalSection(&consoleLock);

	printf("\n---------------------------------\n");
	printf("User %d primio poruku\n", userId);
	printf("Topic : %s\n", topic);
	printf("Value : %s\n", value);
	printf("---------------------------------\n");

	LeaveCriticalSection(&consoleLock);
}

