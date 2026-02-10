#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "Queue.h"

void initializeQueue(Queue* q, int Number_Of_Workers)
{
    q->front = 0;
    q->back = 0;

    InitializeCriticalSection(&q->cs);

    q->elementsSemaphore = CreateSemaphore(
        NULL,
        0,             
        MAX_SIZE,
        NULL
    );

    q->spacesSemaphore = CreateSemaphore(
        NULL,
        MAX_SIZE,   
        MAX_SIZE,
        NULL
    );
}

void enqueue(Queue* q, const char* value)
{
    WaitForSingleObject(q->spacesSemaphore, INFINITE);

    EnterCriticalSection(&q->cs);

    strcpy(q->items[q->back], value);
    q->back = (q->back + 1) % MAX_SIZE;

    LeaveCriticalSection(&q->cs);

    ReleaseSemaphore(q->elementsSemaphore, 1, NULL);
}

void dequeue(Queue* q, char* out)
{
    WaitForSingleObject(q->elementsSemaphore, INFINITE);

    EnterCriticalSection(&q->cs);

    strcpy(out, q->items[q->front]);
    q->front = (q->front + 1) % MAX_SIZE;

    LeaveCriticalSection(&q->cs);

    ReleaseSemaphore(q->spacesSemaphore, 1, NULL);
}

void destroyQueue(Queue* q)
{
    CloseHandle(q->elementsSemaphore);
    CloseHandle(q->spacesSemaphore);
    DeleteCriticalSection(&q->cs);
}
