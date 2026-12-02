// FUN_020a12ec - readable. matched: src/arm9/FUN_020a12ec.c
/* Count all discovered item bits set inside a 4x3-byte item catalog grid. */
#include <psz_hud_sys.h>

int ItemCatalog_CountGridBits(const ItemCatalogGrid *grid)
{
    int total = 0;
    int row_idx;
    int col_idx;

    for (row_idx = 0; row_idx < ITEM_CATALOG_GRID_ROWS; row_idx++) {
        for (col_idx = 0; col_idx < ITEM_CATALOG_GRID_COLS; col_idx++) {
            const u8 *row_ptr = grid->rows[row_idx];
            u32 mask_val = row_ptr[col_idx];
            int bit_idx;
            for (bit_idx = 0; bit_idx < 8; bit_idx++) {
                if ((1 << bit_idx) & mask_val)
                    total++;
            }
        }
    }
    return total;
}
