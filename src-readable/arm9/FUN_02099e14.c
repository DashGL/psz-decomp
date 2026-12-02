// FUN_02099e14 - readable. matched: src/arm9/FUN_02099e14.c
/* Look up an entry in the 5x5 NPC grid table, returning the static fallback cell when out of range. */
#include <psz_ui_v5.h>

NpcGridCell *NpcTable_GetGridCell(NpcDataTable *table, s32 col_idx, s32 row_idx)
{
    NpcGridCell *cells = table->grid_cells;

    if (cells && col_idx >= 0 && col_idx < NPC_TABLE_GRID_DIM && row_idx >= 0 && row_idx < NPC_TABLE_GRID_DIM)
        return &cells[col_idx + NPC_TABLE_GRID_DIM * row_idx];
    return g_NpcDefaultGridCell;
}
