// FUN_020294a4 - readable. matched: src/arm9/FUN_020294a4.c
/* Match host_name against an X.509 certificate CN pattern supporting '*' label wildcards. */
#include "psz_nns_arm_v3.h"

s32 CPSi_MatchCertHostname(const s8 *host_name, const s8 *pattern)
{
    while (1) {
        s8 pat_ch;
        s8 host_ch;
        while ((pat_ch = *pattern++, host_ch = *host_name++, host_ch == pat_ch)) {
            if (!host_ch)
                return 0;
        }
        if (pat_ch != '*')
            return 1;
        host_name--;
        {
            s32 host_len = NNS3_S32(CPSi_HostnameLabelLen(host_name));
            s32 pat_len = NNS3_S32(CPSi_HostnameLabelLen(pattern));
            if (pat_len > host_len)
                return 1;
            host_name += host_len - pat_len;
        }
    }
}
