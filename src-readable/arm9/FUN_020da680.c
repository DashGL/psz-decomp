// FUN_020da680 - readable. matched: src/arm9/FUN_020da680.c
/* Build a 10-byte NATNeg cookie message with magic header and send it via the master connection. */
#include "psz_upper_v8.h"

s32 Sb_SendNatNegCookie(void *slist, u32 ip, u16 port, u32 cookie)
{
    u8 pkt[12];
    pkt[0] = 0xfd;
    pkt[1] = 0xfc;
    pkt[2] = 0x1e;
    pkt[3] = 0x66;
    pkt[4] = 0x6a;
    pkt[5] = 0xb2;
    cookie = UPPER8_BSWAP32_BYTE_U32(cookie);
    UPPER8_COPY_U32_BYTES(pkt + 6, &cookie);
    return Sb_SendMasterMessage(slist, ip, port, pkt, SB_NATNEG_PACKET_LEN);
}
