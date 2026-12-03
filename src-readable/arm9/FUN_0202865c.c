// FUN_0202865c - readable. matched: src/arm9/FUN_0202865c.c
/* Parse or resolve an IPv4 address string and store the result in network byte order. */
#include <psz_nns_arm_v2.h>

s32 SOC_InetAtoN(const char *host_str, u32 *out_net_ip)
{
    u32 host_ip = SOCL_GetHostByNameRaw(host_str);

    if (!host_ip)
        return 0;
    *out_net_ip = NNS2_SWAP32(host_ip);
    return 1;
}
