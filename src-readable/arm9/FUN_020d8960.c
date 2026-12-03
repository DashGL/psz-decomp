// FUN_020d8960 - readable. matched: src/arm9/FUN_020d8960.c
/* Tear down a ServerBrowser's server list and query engine, then free the browser object. */
#include "psz_upper_v3.h"

void ServerBrowser_Free(ServerBrowser *browser)
{
    SbServerList_Cleanup(&browser->server_list);
    SbQueryEngine_Shutdown(&browser->query_engine);
    GsMem_Free(browser);
}
