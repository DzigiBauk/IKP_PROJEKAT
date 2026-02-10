#pragma once

typedef enum {
	FUSE,			//status
	BREAKER,		//status
	SEC_A,			//analog
	SEC_B,			//analog
	ANY_TYPE		//za sve
} TYPE;

typedef enum {
	STATUS,
	ANALOG
} SIGNAL;


typedef struct {
	unsigned int num;
	SIGNAL signal;
	TYPE type;
} PUBLISHER;


typedef struct {
	unsigned int num; 
	SIGNAL signal;
	TYPE type;
} SUBSCRIBER;

typedef struct {
	unsigned int num;
	unsigned int loc;
} PUBLISHER2;


//dekleracije funkcija
void Connect();
void Subscribe(void* topic);
void Publish(void* topic, void* message);



#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
