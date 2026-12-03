// FUN_020d8a80 - readable. matched: src/arm9/FUN_020d8a80.c
/* Resolve a dotted IPv4 address and send a NATNeg cookie to the target server. */
#include "psz_upper_v5.h"

s32 ServerBrowser_SendNatNegToIp(SbServerBrowser *browser, const char *ip_str, s32 host_port, s32 cookie)
{
    s32 ip_addr = GsSocket_InetAddr(ip_str);
    return SbServerList_SendNatNegCookie(browser->server_list_embed, ip_addr, UPPER5_BSWAP16(host_port), cookie);
}
