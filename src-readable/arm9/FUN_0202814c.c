// FUN_0202814c - readable. matched: src/arm9/FUN_0202814c.c
/* Transmit data on a connected socket without specifying a destination address. */
#include <psz_nns_arm_v2.h>

s32 SOC_Send(s32 sock_fd, s32 buf, s32 len, s32 flags)
{
    return SOCL_WriteTo(sock_fd, buf, len, 0, 0, flags);
}
