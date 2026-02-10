#include "HashMap.h"
#include <stdio.h>

static int hashFunction(struct hashMap* mp, const char* key)
{
    int sum = 0;
    int factor = 31;

    for (int i = 0; i < strlen(key); i++) {
        sum = (sum + (key[i] * factor)) % mp->capacity;
        factor = (factor * 31) % 1000000;
    }

    return sum;
}

void initializeHashMap(struct hashMap* mp)
{
    InitializeCriticalSection(&mp->lock);

    mp->capacity = HASHMAP_CAPACITY;
    mp->numOfElements = 0;

    mp->arr = (struct node**)malloc(sizeof(struct node*) * mp->capacity);

    for (int i = 0; i < mp->capacity; i++)
        mp->arr[i] = NULL;
}

void insert_element(struct hashMap* mp, const char* key, const char* value)
{
    EnterCriticalSection(&mp->lock);

    int bucketIndex = hashFunction(mp, key);

    struct node* newNode = (struct node*)malloc(sizeof(struct node));

    newNode->key = _strdup(key);
    newNode->value = _strdup(value);
    newNode->next = mp->arr[bucketIndex];

    mp->arr[bucketIndex] = newNode;

    mp->numOfElements++;

    LeaveCriticalSection(&mp->lock);

}

char* search_element(struct hashMap* mp, const char* key)
{
    int bucketIndex = hashFunction(mp, key);

    struct node* current = mp->arr[bucketIndex];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0)
            return current->value;

        current = current->next;
    }

    return NULL;
}

void delete_element(struct hashMap* mp, const char* key)
{
    int bucketIndex = hashFunction(mp, key);

    struct node* curr = mp->arr[bucketIndex];
    struct node* prev = NULL;

    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {

            if (prev == NULL)
                mp->arr[bucketIndex] = curr->next;
            else
                prev->next = curr->next;

            free(curr->key);
            free(curr->value);
            free(curr);

            mp->numOfElements--;
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

void freeHashMap(struct hashMap* mp)
{
    for (int i = 0; i < mp->capacity; i++) {
        struct node* curr = mp->arr[i];

        while (curr != NULL) {
            struct node* temp = curr;
            curr = curr->next;

            free(temp->key);
            free(temp->value);
            free(temp);
        }
    }

    free(mp->arr);
}
