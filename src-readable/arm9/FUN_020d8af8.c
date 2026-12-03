// FUN_020d8af8 - readable. matched: src/arm9/FUN_020d8af8.c
/* Halt active ServerBrowser operations and clear all servers from its server list. */
#include "psz_upper_v3.h"

void ServerBrowser_Clear(ServerBrowser *browser)
{
    ServerBrowser_Halt(browser);
    SbServerList_Clear(&browser->server_list);
}
