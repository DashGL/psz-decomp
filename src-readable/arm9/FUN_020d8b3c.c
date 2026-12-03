// FUN_020d8b3c - readable. matched: src/arm9/FUN_020d8b3c.c
/* Return the number of discovered servers in a ServerBrowser instance. */
#include "psz_upper_v1.h"

s32 ServerBrowser_Count(ServerBrowser *browser)
{
    return SbServerList_GetCount(browser->server_list);
}
