// FUN_02028360 - readable. matched: src/arm9/FUN_02028360.c
/* Return the local host IPv4 address converted to network byte order. */
#include <psz_nns_arm_v2.h>

u32 SOC_GetHostID(void)
{
    u32 host_ip = SOCL_GetHostID();

    return NNS2_SWAP32(host_ip);
}
