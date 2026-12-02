// FUN_02099d44 - readable. matched: src/arm9/FUN_02099d44.c
/* Read cell [row][col] from the 5x3 NPC data matrix, or write the default value if out of range. */
#include <psz_net_ext.h>

extern s32 g_NpcDataMatrix[NPC_SLOT_COUNT][NPC_DATA_SUB_COUNT];
extern s32 g_NpcDataMatrixDefault;

void NpcDataMgr_GetMatrixCell(s32 *out_val, NpcDataMgr *mgr, s32 row_idx, s32 col_idx)
{
    if (row_idx >= 0 && row_idx < NPC_SLOT_COUNT && col_idx >= 0 && col_idx < NPC_DATA_SUB_COUNT)
        *out_val = g_NpcDataMatrix[row_idx][col_idx];
    else
        *out_val = g_NpcDataMatrixDefault;
}
