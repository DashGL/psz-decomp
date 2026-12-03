// FUN_020e4fd4 - readable. matched: src/arm9/FUN_020e4fd4.c
/* Populate the static connected-AID list from active peer bits and return count. */
#include "psz_upper_v6.h"

u32 DwcMatch_CopyConnectedAidList(void **out_list)
{
    s32 slot_idx;
    if (!Upper6_DwcMatch_GetCtrl())
        return 0;
    MI_CpuFill8(g_DwcConnectedAidBuf, 0, DWC_CONN_MAX_SLOTS);
    for (slot_idx = 0; slot_idx <= Upper6_DwcMatch_GetCtrl()->active_client_count; slot_idx++) {
        DwcMatchCtrl *ctrl_bitmap = Upper6_DwcMatch_GetCtrl();
        DwcMatchCtrl *ctrl_aids = Upper6_DwcMatch_GetCtrl();
        if (!(ctrl_bitmap->aid_bitmap & (1u << ctrl_aids->peer_aids[slot_idx])))
            break;
        g_DwcConnectedAidBuf[slot_idx] = Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx];
    }
    *out_list = g_DwcConnectedAidBuf;
    return Upper6_DwcMatch_GetCtrl()->active_client_count + 1;
}
