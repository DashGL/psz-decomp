// FUN_020d9d58 - readable. matched: src/arm9/FUN_020d9d58.c
/* Store an application user-data word on a ServerBrowsing server list. */
#include "psz_upper_v1.h"

void SbServerList_SetUserData(SbServerList *server_list, u32 user_data)
{
    server_list->user_data = user_data;
}
