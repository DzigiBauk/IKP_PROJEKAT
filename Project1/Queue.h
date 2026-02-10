#pragma once
#include <windows.h>

#define MAX_SIZE 100
#define MAX_MSG 256

typedef struct {
    char items[MAX_SIZE][MAX_MSG];
    int front;
    int back;

    CRITICAL_SECTION cs;
    HANDLE elementsSemaphore;
    HANDLE spacesSemaphore;
} Queue;

void initializeQueue(Queue* q, int Number_Of_Workers);
void enqueue(Queue* q, const char* value);
void dequeue(Queue* q, char* out);
void destroyQueue(Queue* q);
