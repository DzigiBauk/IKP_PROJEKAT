#pragma once
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#include <winsock2.h>

extern SOCKET engineSocket;

int network_init();
void network_cleanup();

int send_publisher_id(int publisherId);
int publish_data(int publisherId, const char* payload);
int send_identity();