#include "subscriber_user.h"
#include "subscriber_console.h"

static USER_SUBSCRIBER users[MAX_SUBSCRIBERS];
static int userCount = 0;

void create_users(int count) {
    if (count > MAX_SUBSCRIBERS)
        count = MAX_SUBSCRIBERS;

    userCount = count;

    for (int i = 0; i < userCount; i++) {
        users[i].userId = i;   
        users[i].subCount = 0;
    }
}

USER_SUBSCRIBER* get_user(int userId) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].userId == userId) {
            return &users[i];
        }
    }
    return NULL;
}

void subscribe_user(int userId, const char* topic)
{
    USER_SUBSCRIBER* user = get_user(userId);

    if (user == NULL) {
        printf("GRESKA: user %d ne postoji!\n", userId);
        return;
    }

    if (user->subCount >= MAX_PUBS) {
        printf("User %d je dostigao max broj topic-a\n", userId);
        return;
    }

    if (topic == NULL) {
        printf("Topic je NULL!\n");
        return;
    }

    strcpy_s(user->topics[user->subCount], 64, topic);
    user->subCount++;

    print_subscription(userId, topic);
}


