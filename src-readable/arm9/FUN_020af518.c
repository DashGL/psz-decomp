// FUN_020af518 - readable. matched: src/arm9/FUN_020af518.c
/* Lazily allocate and construct the four stacked panel rows in menu with advancing tile offsets. */
#include <psz_shop_ui.h>

void ShopMenu_AllocPanelRows(ShopMenuRows *menu)
{
    int tile_off = SHOP_PANEL_INIT_OFFSET;
    int row_idx;

    for (row_idx = 0; row_idx < SHOP_PANEL_ROW_COUNT; row_idx++) {
        if (!menu->rows[row_idx]) {
            int row_arg = SHOP_PANEL_BASE_ARG + row_idx * SHOP_PANEL_ARG_STRIDE;
            ShopPanelRow *row = psz_new(SHOP_PANEL_ROW_BYTES);

            if (row)
                row = ShopPanelRow_Ctor(row, SHOP_PANEL_TYPE_DEFAULT, row_arg, tile_off);
            menu->rows[row_idx] = row;
            tile_off += row->tile_stride;
        }
    }
}
