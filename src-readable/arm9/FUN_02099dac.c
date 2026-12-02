// FUN_02099dac - readable. matched: src/arm9/FUN_02099dac.c
/* Return the 28-byte grid cell for bounded (col 0..4, row 0..4, sub 0..2), or cell 0 as fallback. */
#include <psz_net_ext.h>

NpcDataCell *NpcDataMgr_GetGridCell(NpcDataMgr *mgr, s32 col_idx, s32 row_idx, s32 sub_idx)
{
    if (sub_idx >= 0 && sub_idx < NPC_DATA_SUB_COUNT
        && col_idx >= 0 && col_idx < NPC_SLOT_COUNT
        && row_idx >= 0 && row_idx < NPC_SLOT_COUNT)
        return &mgr->grid_cells[3 * col_idx + 15 * row_idx + sub_idx];
    return mgr->grid_cells;
}
