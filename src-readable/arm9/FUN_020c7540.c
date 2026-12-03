// FUN_020c7540 - readable. matched: src/arm9/FUN_020c7540.c
/* Send a datagram on a DS socket after copying the 8-byte sockaddr and setting its length byte. */
#include "psz_upper_v2.h"

s32 GsSocket_SendTo(s32 sock, const void *buf, s32 len, s32 flags, const u8 *addr, s32 addr_len)
{
    u8 local_addr[GS_SOCK_ADDR_LEN];
    const u8 *read_ptr = addr;
    u8 *write_ptr = local_addr;
    u32 remaining = GS_SOCK_ADDR_LEN;
    do {
        *write_ptr++ = *read_ptr++;
    } while (--remaining);
    local_addr[0] = addr_len;
    return GsSocket_WrapError(Soc_SendTo(sock, buf, len, flags, local_addr), GS_SOCK_ERR_RET);
}
