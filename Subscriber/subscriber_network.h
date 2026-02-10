#include "subscriber_config.h"
#include "subscriber_protocol.h"

int network_init();
void network_cleanup();
int send_to_engine(const char* buffer, int size);
DWORD WINAPI receive_thread(LPVOID param);
int request_publishers_list();
int send_identity();

