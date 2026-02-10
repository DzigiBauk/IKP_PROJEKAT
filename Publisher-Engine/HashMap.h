#pragma once
#include <stdlib.h>
#include <string.h>
#include<windows.h>

#define HASHMAP_CAPACITY 1000

struct node {
    char* key;
    char* value;
    struct node* next;
};

struct hashMap {
    int numOfElements;
    int capacity;
    struct node** arr;
    CRITICAL_SECTION lock;
};

void initializeHashMap(struct hashMap* mp);
void insert_element(struct hashMap* mp, const char* key, const char* value);
char* search_element(struct hashMap* mp, const char* key);
void delete_element(struct hashMap* mp, const char* key);
void freeHashMap(struct hashMap* mp);
