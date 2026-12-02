// FUN_02093bdc - readable. matched: src/arm9/FUN_02093bdc.c
/* Invoke virtual deleting destructors on both MsgTable slots and null them out. */
#include <psz_msg_ui.h>

MsgTableMgr *MsgTableMgr_ClearSlots(MsgTableMgr *mgr)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < MSG_TABLE_SLOT_COUNT; slot_idx++) {
        MsgTable *table = mgr->slots[slot_idx];

        if (table) {
            if (table)
                MsgTable_VirtualDelete(table);
            mgr->slots[slot_idx] = 0;
        }
    }
    return mgr;
}
