// FUN_020a1320 - readable. matched: src/arm9/FUN_020a1320.c
/* Return the number of discovered items in a 1-based item catalog category. */
#include <psz_hud_sys.h>

int ItemCatalog_CountCategory(const ItemCatalogLedger *catalog, int category_id)
{
    int cat_idx = category_id - 1;

    if (cat_idx >= 0 && cat_idx < ITEM_CATALOG_GRID_COUNT)
        return ItemCatalog_CountGridBits(&catalog->grids[cat_idx]);
    if (cat_idx == ITEM_CATALOG_SPECIAL_CAT) {
        int total = 0;
        int byte_idx;
        u32 mask_val;
        int bit_idx;
        for (byte_idx = 0; byte_idx < ITEM_CATALOG_SPECIAL_BYTES; byte_idx++) {
            mask_val = catalog->special_bits[byte_idx];
            for (bit_idx = 0; bit_idx < 8; bit_idx++) {
                if ((1 << bit_idx) & mask_val)
                    total++;
            }
        }
        return total;
    }
    return 0;
}
