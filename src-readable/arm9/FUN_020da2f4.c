// FUN_020da2f4 - readable. matched: src/arm9/FUN_020da2f4.c
/* Parse a 6-byte delete-server master message and remove the matching server from the list. */
#include "psz_upper_v8.h"

s32 Sb_ProcessDeleteServer(SbServerList *slist, const u8 *msg, s32 msg_len)
{
    u16 port;
    u32 ip;
    s32 found_idx;
    if (msg_len < SB_DELETE_SERVER_MIN_LEN)
        return SB_DELETE_SERVER_ERR_SHORT;
    UPPER8_COPY_U32_BYTES(&ip, msg);
    UPPER8_COPY_U16_BYTES(&port, msg + 4);
    found_idx = Sb_ServerListFindByIpPort(slist, ip, port);
    if (found_idx == -1)
        return 0;
    Sb_ServerListRemoveAt(slist, found_idx);
    return 0;
}
