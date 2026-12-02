// FUN_020a12a4 - readable. matched: src/arm9/FUN_020a12a4.c
/* Validate an item ID and record it in the 16-category grid or special 64-bit table. */
#include <psz_hud_sys.h>

void ItemCatalog_RegisterItem(ItemCatalogLedger *catalog, const ItemCatalogId *item_id)
{
    u32 cat_idx;
    u32 bit_pos;

    if (!ItemId_IsValid(item_id, 0))
        return;
    cat_idx = item_id->category_code - 1u;
    if (cat_idx < ITEM_CATALOG_GRID_COUNT)
        ItemCatalog_SetGridBit(&catalog->grids[cat_idx], item_id);
    else if (cat_idx == ITEM_CATALOG_SPECIAL_CAT) {
        bit_pos = item_id->row_or_bit;
        if ((bit_pos >> 3) < ITEM_CATALOG_SPECIAL_BYTES)
            catalog->special_bits[bit_pos >> 3] |= Hud_BitU8(bit_pos);
    }
}
