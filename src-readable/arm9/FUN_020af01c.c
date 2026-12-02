// FUN_020af01c - readable. matched: src/arm9/FUN_020af01c.c
/* Construct a shop range cursor with its vtable, zeroed index, and inclusive bounds. */
#include <psz_ui_v2.h>

ShopRangeCursor *ShopRangeCursor_Ctor(ShopRangeCursor *cursor, u32 min_val, u32 max_val)
{
    cursor->vtable = g_ShopRangeCursorVtable;
    cursor->current_index = 0;
    cursor->min_value = min_val;
    cursor->max_value = max_val;
    return cursor;
}
