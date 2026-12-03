// FUN_020d8b30 - readable. matched: src/arm9/FUN_020d8b30.c
/* Retrieve the server entry at the given index from a ServerBrowser instance. */
#include "psz_upper_v1.h"

void *ServerBrowser_GetServer(ServerBrowser *browser, s32 index)
{
    return SbServerList_GetServerAt(browser->server_list, index);
}
