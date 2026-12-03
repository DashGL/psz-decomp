// FUN_020d8ad0 - readable. matched: src/arm9/FUN_020d8ad0.c
/* Advance both the query engine and server list state machines of a ServerBrowser. */
#include "psz_upper_v3.h"

s32 ServerBrowser_Think(ServerBrowser *browser)
{
    SbQueryEngine_Think(&browser->query_engine);
    return SbServerList_Think(&browser->server_list);
}
