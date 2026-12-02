// FUN_020a1278 - readable. matched: src/arm9/FUN_020a1278.c
/* Mark an item's bit within a 4x3-byte (96-bit) item catalog category grid. */
#include <psz_hud_sys.h>

void ItemCatalog_SetGridBit(ItemCatalogGrid *grid, const ItemCatalogId *item_id)
{
    u32 sub_bits = item_id->sub_id;
    u32 row_idx = item_id->row_or_bit;
    u32 col_idx = sub_bits >> 3;

    if (col_idx < ITEM_CATALOG_GRID_COLS && row_idx < ITEM_CATALOG_GRID_ROWS)
        grid->rows[row_idx][col_idx] |= Hud_BitU8(sub_bits);
}
