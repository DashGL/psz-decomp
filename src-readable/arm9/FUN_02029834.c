// FUN_02029834 - readable. matched: src/arm9/FUN_02029834.c
/* Select the first locally supported cipher suite present in the peer's cipher list. */
#include "psz_nns_arm_v3.h"

u16 CPSi_SslSelectCipherSuite(u32 list_addr, s32 count, u32 stride)
{
    u16 *supported = g_CpsSslGlobalCfgDat.ciphers;
    u32 idx;

    for (idx = 0; idx < CPS_SSL_CIPHER_COUNT; idx++) {
        if (CPSi_SslFindCipherInList(list_addr, count, stride, supported[idx]))
            return g_CpsSslGlobalCfgDat.ciphers[idx];
    }
    return 0;
}
