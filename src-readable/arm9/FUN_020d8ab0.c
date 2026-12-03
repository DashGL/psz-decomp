// FUN_020d8ab0 - readable. matched: src/arm9/FUN_020d8ab0.c
/* Find a server in a ServerBrowser's list and remove it if present. */
#include "psz_upper_v3.h"

void ServerBrowser_RemoveServer(ServerBrowser *browser, void *server)
{
    s32 server_idx = SbServerList_FindServer(&browser->server_list, server);
    if (server_idx != -1)
        SbServerList_RemoveServer(&browser->server_list, server_idx);
}
