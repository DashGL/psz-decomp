// FUN_0202fa74 - readable. matched: src/arm9/FUN_0202fa74.c
/* Insert or refresh a scanned AP BSS descriptor and link level in the WCM AP list. */
#include "psz_nns_arm_v4.h"

void WCMi_EntryApList(const WcmBssDesc4 *bss_desc, u16 link_level)
{
    WcmWork4 *work = WCMi_GetSystemWork4();
    WcmApListNode4 *slot;

    if (!work)
        return;
    if (work->ap_list_locked || bss_desc->game_info_len)
        return;
    slot = WCMi_FindApListByBssid4(&bss_desc->bssid_head);
    if (!slot)
        slot = WCMi_AllocApListSlot();
    if (!slot && work->ap_list_mode == 1)
        slot = WCMi_GetApListHead4();
    if (!slot)
        return;
    slot->link_level = link_level;
    MI_CpuCopyFast(bss_desc, slot->bss_desc, WCM_BSS_DESC_BYTES);
    WCMi_TouchApListNode(slot);
}
