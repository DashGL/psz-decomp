// FUN_020dc540 - readable. matched: src/arm9/FUN_020dc540.c
/* Populate a SOC IP configuration structure from default values and the active user AP slot's static/DHCP settings. */
#include "psz_upper_v9.h"

void DwcAc_FillIpConfig(const s32 *soc_params, DwcAcWork *work, DwcAcIpConfig *cfg_out)
{
    Upper9_CpuCopy8(&g_DwcAcDefaultIpConfig, cfg_out, DWC_AC_IP_CONFIG_SIZE);
    cfg_out->alloc_fn = soc_params[0];
    cfg_out->free_fn = soc_params[1];
    if (work->active_ap_type < DWC_AC_USER_AP_TYPE_LIMIT) {
        s32 slot_idx = DwcAc_MapApTypeToSlot(work->active_ap_type);
        DwcAcConfigSlot *slot = UPPER9_AC_CONFIG_AT(work, slot_idx);
        if (slot->ip[0]) {
            cfg_out->use_dhcp = 0;
            cfg_out->ip_addr = DwcAc_PackIpBytes(slot->ip);
            cfg_out->netmask = DwcAc_PrefixToMask(slot->subnet_bits);
            cfg_out->gateway = DwcAc_PackIpBytes(slot->gateway);
            cfg_out->dns1 = DwcAc_PackIpBytes(slot->dns1);
            cfg_out->dns2 = DwcAc_PackIpBytes(slot->dns2);
        } else {
            cfg_out->use_dhcp = 1;
            cfg_out->ip_addr = 0;
            cfg_out->netmask = 0;
            cfg_out->gateway = 0;
            cfg_out->dns1 = 0;
            cfg_out->dns2 = 0;
        }
    }
}
