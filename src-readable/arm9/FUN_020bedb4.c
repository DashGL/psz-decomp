// FUN_020bedb4 - readable. matched: src/arm9/FUN_020bedb4.c
/* Reset the three group list sentinel heads and all 100 collision slots. */
#include <psz_engine_v4.h>

void Col2DMgr_InitSlots(Col2DMgr *mgr)
{
    s32 slot_idx;

    Col2DSlot_Reset(&mgr->list_heads[0]);
    Col2DSlot_Reset(&mgr->list_heads[1]);
    Col2DSlot_Reset(&mgr->list_heads[2]);
    for (slot_idx = 0; slot_idx < COL2D_SLOT_CAPACITY; slot_idx++)
        Col2DSlot_Reset(&mgr->slots[slot_idx]);
}
