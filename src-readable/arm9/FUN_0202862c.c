// FUN_0202862c - readable. matched: src/arm9/FUN_0202862c.c
/* Format an IPv4 address into the static dotted-decimal string buffer. */
#include <psz_nns_arm_v2.h>

char *SOC_InetNtoA(SocInAddr in_addr)
{
    SOC_InetNtoP(SOC_AF_INET, &in_addr, g_SocInetNtoABuf, SOC_INET_ADDRSTRLEN);
    return g_SocInetNtoABuf;
}
