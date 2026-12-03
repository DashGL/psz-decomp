// FUN_020d8a48 - readable. matched: src/arm9/FUN_020d8a48.c
/* Resolve a dotted IPv4 address and send a message to the target server. */
#include "psz_upper_v5.h"

s32 ServerBrowser_SendMessageToIp(SbServerBrowser *browser, const char *ip_str, s32 host_port, const void *data, s32 length)
{
    s32 ip_addr = GsSocket_InetAddr(ip_str);
    return SbServerList_SendMessage(browser->server_list_embed, ip_addr, UPPER5_BSWAP16(host_port), data, length);
}
