#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#include<stdio.h>
#include<winsock2.h>
#include<ws2tcpip.h>
#include<windows.h>

void console_init();
void print_publishers_list(int* pubs, int count);
void print_subscription(int userId, const char* topic); 
void print_notification(int userId, const char* topic, const char* value);

