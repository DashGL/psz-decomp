// FUN_020d8f78 - readable. matched: src/arm9/FUN_020d8f78.c
/* Find the index of a server in an SbServerList matching public IP and query port. */
#include "psz_upper_v8.h"

s32 Sb_ServerListFindByIpPort(SbServerList *slist, u32 ip, u16 port)
{
    s32 total = Gs_ArrayLength(slist->servers);
    SbServer *candidate;
    s32 idx;
    for (idx = 0; idx < total; idx++) {
        candidate = *(SbServer **)Gs_ArrayNth(slist->servers, idx);
        if (ip == Sb_ServerGetPublicIp(candidate) && port == Sb_ServerGetQueryPort(candidate))
            return idx;
    }
    return -1;
}
