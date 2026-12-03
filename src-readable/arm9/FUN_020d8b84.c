// FUN_020d8b84 - readable. matched: src/arm9/FUN_020d8b84.c
/* Return the client's discovered public IPv4 address from a ServerBrowser instance. */
#include "psz_upper_v1.h"

u32 ServerBrowser_GetMyPublicIP(ServerBrowser *browser)
{
    return browser->my_public_ip;
}
