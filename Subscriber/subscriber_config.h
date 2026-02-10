#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define _WINSOCKAPI_

#include<stdio.h>
#include<winsock2.h>
#include<ws2tcpip.h>
#include<windows.h>


#define ENGINE_IP   "127.0.0.1"
#define ENGINE_PORT	50024

#define MAX_SUBSCRIBERS 1000
#define MAX_PUBS  150
