// FUN_02027fe4 - readable. matched: src/arm9/FUN_02027fe4.c
/* Create a TCP or UDP socket using the default SOCL socket configuration preset. */
#include <psz_nns_arm_v2.h>

s32 SOC_Socket(s32 domain, s32 sock_type)
{
    if (sock_type == SOC_SOCK_STREAM)
        return SOCL_CreateSocket(k_SoclParamDefaultTcp, sock_type);
    return SOCL_CreateSocket(k_SoclParamDefaultUdp, sock_type);
}
