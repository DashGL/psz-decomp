// FUN_02028398 - readable. matched: src/arm9/FUN_02028398.c
/* Convert primary and secondary DNS addresses from network byte order and register them. */
#include <psz_nns_arm_v2.h>

s32 SOC_SetResolver(const u32 *dns1_net, const u32 *dns2_net)
{
    u32 net2 = *dns2_net;
    u32 net1 = *dns1_net;
    u32 host1 = NNS2_SWAP32(net1);
    u32 host2 = NNS2_SWAP32(net2);

    return SOCL_SetResolver(host1, host2);
}
