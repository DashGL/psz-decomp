// FUN_020dc648 - readable. matched: src/arm9/FUN_020dc648.c
/* Apply manually configured DNS servers to SOC when the active user AP uses DHCP with custom DNS. */
#include "psz_upper_v9.h"

void DwcAc_ApplyStaticDns(DwcAcWork *work)
{
    s32 primary_dns;
    s32 secondary_dns;
    if (work->active_ap_type < DWC_AC_USER_AP_TYPE_LIMIT) {
        s32 slot_idx = DwcAc_MapApTypeToSlot(work->active_ap_type);
        s32 dns_sum = work->configs[slot_idx].dns1[0] + work->configs[slot_idx].dns1[1] +
                      work->configs[slot_idx].dns1[2] + work->configs[slot_idx].dns1[3];
        if (!work->configs[slot_idx].ip[0] && dns_sum) {
            primary_dns = DwcAc_PackIpBytes(work->configs[slot_idx].dns1);
            secondary_dns = DwcAc_PackIpBytes(work->configs[slot_idx].dns2);
            Upper9_SocSetResolver(&primary_dns, &secondary_dns);
        }
    }
}
