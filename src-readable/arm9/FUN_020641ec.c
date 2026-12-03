// FUN_020641ec - readable. matched: src/arm9/FUN_020641ec.c
/* Disconnect a multiboot child AID and clear its per-child state, file assignment bitmaps, and cache. */
#include "psz_arm_tail_v1.h"

void MBi_ClearChildSlot(u32 aid)
{
    s8 file_id;

    WM_Disconnect(AT1_FN_PTR(MBi_WmParentCallback), aid);
    if (!aid || aid >= 16)
        return;
    g_MbCommonHeader.parent_work->child_version[aid - 1] = 0;
    AT1_MI_CpuFill8(&g_MbCommonHeader.parent_work->child_ggid[aid - 1], 0, 4);
    AT1_MI_CpuFill8(g_MbCommonHeader.parent_work->child_info[aid - 1], 0, 0x16);
    MBi_ClearChildCache(aid);
    g_MbCommonHeader.parent_work->child_recv_flag[aid - 1] = 0;
    file_id = g_MbCommonHeader.parent_work->child_file_id[aid - 1];
    if (file_id != -1) {
        u32 slot_off = AT1_MB_FILE_SLOT_OFF(file_id);
        AT1_MB_FILE_SLOT_AT(slot_off)->file_target_bmp &= ~(1 << aid);
        AT1_MB_FILE_SLOT_AT(slot_off)->file_cancel_bmp |= (1 << aid);
        g_MbCommonHeader.parent_work->child_file_id[AT1_INT(aid) - 1] = -1;
        AT1_MB_FILE_SLOT_AT(slot_off)->file_update_bmp &= ~(1 << aid);
    }
    if (g_MbCommonHeader.parent_work->connected_bitmap & (1 << aid)) {
        g_MbCommonHeader.parent_work->connected_count--;
        g_MbCommonHeader.parent_work->connected_bitmap &= ~(1 << aid);
    }
    g_MbCommonHeader.parent_work->child_state[aid - 1] = 0;
}
