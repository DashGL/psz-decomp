// FUN_020af5bc - readable. matched: src/arm9/FUN_020af5bc.c
/* Map a 1-based icon index (1..4) to its 16-bit icon ID, or 0 if out of range. */
#include <psz_shop_ui.h>

u32 ShopUi_LookupIconId(int icon_idx)
{
    u32 icon_id = 0;

    if (icon_idx >= SHOP_ICON_INDEX_MIN && icon_idx < SHOP_ICON_INDEX_MAX)
        icon_id = g_ShopIconIdTable[icon_idx - 1];
    return icon_id;
}
