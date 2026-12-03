// FUN_020286ac - readable. matched: src/arm9/FUN_020286ac.c
/* Format an AF_INET IPv4 address into a caller-provided dotted-decimal string buffer. */
#include <psz_nns_arm_v2.h>

char *SOC_InetNtoP(s32 addr_family, const void *src_addr, char *dst_buf, u32 dst_len)
{
    u32 raw_addr;
    u8 octets[4];

    if (addr_family != SOC_AF_INET)
        return 0;
    if (dst_len < SOC_INET_ADDRSTRLEN)
        return 0;
    MI_CpuCopy8(src_addr, &raw_addr, 4);
    SOC_U32to4U8(raw_addr, octets);
    OS_SNPrintf(dst_buf, SOC_INET_ADDRSTRLEN, k_SocIpv4FormatStr, octets[3], octets[2], octets[1], octets[0]);
    return dst_buf;
}
