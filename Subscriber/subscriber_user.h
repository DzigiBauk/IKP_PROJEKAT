#include "subscriber_config.h"

typedef struct {
    int userId;
    char topics[MAX_PUBS][64];
    int subCount;
} USER_SUBSCRIBER;

void create_users(int count);
USER_SUBSCRIBER* get_user(int userId);
void subscribe_user(int userId, const char* topic);