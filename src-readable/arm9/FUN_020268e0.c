// FUN_020268e0 - readable. matched: src/arm9/FUN_020268e0.c
/* Read data from a socket via blocking SSL path or non-blocking receive with blocking fallback. */
#include <psz_nns_arm_v2.h>

s32 SOCL_ReadFrom(SoclSocket *sock, s32 buf, s32 len, s32 out_port, s32 out_ip, s32 flags)
{
    if (sock->flag_mode == SOCL_FLAGMODE_SSL)
        return SOCLi_ReadCall(sock, buf, len, out_port, out_ip);
    {
        s32 bytes_read = SOCLi_ReadNoBlock(sock, buf, len, out_port, out_ip);
        if (bytes_read == SOC_EWOULDBLOCK && (flags & SOCL_READ_NOBLOCK_BIT))
            bytes_read = SOCLi_ReadCall(sock, buf, len, out_port, out_ip);
        return bytes_read;
    }
}
