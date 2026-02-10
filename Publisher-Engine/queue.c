#include <stdio.h>
#include "publisher.h"
#define MAX_SIZE 100


typedef struct {
    PUBLISHER arr[MAX_SIZE];
    int back;
    int front;
}QUEUE;
