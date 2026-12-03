// FUN_0205375c - readable. matched: src/arm9/FUN_0205375c.c
/* Locate a connected child's received Multi-Play data block by AID within a receive header. */
#include "psz_nitro_arm_v5.h"

void *WM_ReadMPData(WMMpRecvHeader *header, u32 aid)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    u16 *entry_ptrs[WM_AID_MAX];
    s32 slot_idx;
    if (WMi_CheckInitialized())
        return 0;
    if (aid < WM_AID_MIN || aid > WM_AID_MAX)
        return 0;
    DC_InvalidateRange(&arm9_work->status->mp_child_bitmap, 2);
    if (!(arm9_work->status->mp_child_bitmap & (1 << aid)))
        return 0;
    if (header->count == 0)
        return 0;
    entry_ptrs[0] = header->data;
    slot_idx = 0;
    do {
        if (entry_ptrs[slot_idx][2] == aid)
            return entry_ptrs[slot_idx];
        slot_idx++;
        entry_ptrs[slot_idx] = WM_MP_RECV_NEXT_ENTRY(entry_ptrs[slot_idx - 1], header->length);
    } while (slot_idx < header->count);
    return 0;
}
