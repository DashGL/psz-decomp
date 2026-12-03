// FUN_020dad3c - readable. matched: src/arm9/FUN_020dad3c.c
/* Record the connected AP type and extract a printable 10-byte SSID tail into the AC info structure. */
#include "psz_upper_v9.h"

void DwcAc_StoreConnectedInfo(u32 ap_index)
{
    u32 resolved_type = g_DwcAcGlobalCtrl.info->forced_ap_type;
    if (!resolved_type)
        resolved_type = DwcAc_MapApTypeToSlot(ap_index);
    g_DwcAcGlobalCtrl.info->ap_type = UPPER9_TO_U8(resolved_type);
    {
        void *wcm_cfg = Upper9_WcmGetConfig(0);
        if (wcm_cfg) {
            Upper9_DcInvalidateRange(wcm_cfg, DWC_AC_CONFIG_COPY_LEN);
            DwcAc_ExtractSsidTail(wcm_cfg, g_DwcAcGlobalCtrl.info->ssid_tail);
        }
    }
    {
        DwcAcInfo *info = g_DwcAcGlobalCtrl.info;
        s32 idx = 0;
        DwcAcInfo *cursor = info;
        for (; idx < DWC_AC_SSID_TAIL_LEN; idx++, cursor = UPPER9_AC_ADVANCE_INFO(cursor)) {
            if (cursor->ssid_tail[0] < 0x20 || cursor->ssid_tail[0] > 0x7e) {
                MI_CpuFill8(info->ssid_tail, 0, DWC_AC_SSID_TAIL_LEN);
                return;
            }
        }
    }
}
