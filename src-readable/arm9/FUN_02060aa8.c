// FUN_02060aa8 - readable. matched: src/arm9/FUN_02060aa8.c
/* Reset per-child receive lengths and dispatch incoming Multi-Play packets for child AIDs 1..15. */
#include "psz_nitro_arm_v5.h"

void MBi_CommParentRecvDataPerChild(WMMpRecvHeader *recv_header)
{
    u16 slot_idx;
    for (slot_idx = 0; slot_idx < MB_MAX_SLOTS; slot_idx++) {
        MBChildRecvSlotView *child_slot = MB_CHILD_SLOT_AT(g_MbParentWork, slot_idx);
        if (child_slot->active)
            child_slot->recv_len = 0;
    }
    g_MbRecvChildCount = 0;
    for (slot_idx = 1; slot_idx <= MB_MAX_CHILD; slot_idx++) {
        u16 *recv_data = WM_ReadMPData(recv_header, slot_idx);
        if (recv_data && *recv_data != 0xffff && *recv_data)
            MBi_CommParentRecvData(recv_data, slot_idx);
    }
}
