// FUN_020c7d1c - readable. matched: src/arm9/FUN_020c7d1c.c
/* Validate a GameSpy availability UDP reply source and header, extracting its 32-bit status word. */
#include "psz_upper_v7.h"

s32 GsAvail_ParseReply(char *pkt_buf, s32 pkt_len, u16 *src_addr, u32 *out_status)
{
    u32 status_word;
    if (pkt_len < GS_AVAIL_MIN_REPLY_LEN)
        return 1;
    if (Upper7_MemCmp(src_addr + 2, g_GsAvailCheckIp, 4))
        return 1;
    if (src_addr[1] != g_GsAvailCheckState.server_port)
        return 1;
    if (Upper7_MemCmp(pkt_buf, g_GsAvailReplyMagic, GS_AVAIL_MAGIC_LEN))
        return 1;
    status_word = ((pkt_buf[3] << 24) & 0xff000000u) | ((pkt_buf[4] << 16) & 0x00ff0000u);
    status_word |= (pkt_buf[5] << 8) & 0x0000ff00u;
    *out_status = status_word | (pkt_buf[6] & 0x000000ffu);
    return 0;
}
