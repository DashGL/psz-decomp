// FUN_020d8ae4 - readable. matched: src/arm9/FUN_020d8ae4.c
/* Halt both the server list transfer and pending server queries on a ServerBrowser. */
#include "psz_upper_v3.h"

void ServerBrowser_Halt(ServerBrowser *browser)
{
    SbServerList_Halt(&browser->server_list);
    SbQueryEngine_Halt(&browser->query_engine);
}
