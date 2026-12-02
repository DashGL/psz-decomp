// FUN_020848e0 - readable. matched: src/arm9/FUN_020848e0.c
/* Conditionally truncate an item field to u8 according to the 47-entry selector table. */
#include <psz_item.h>

#define g_ItemFieldByteFlags G_020F2FE0
extern u8 G_020F2FE0[];

u32 Item_ClampFieldBySelector(int selector, u32 value)
{
    if (selector >= 0 && selector < 47) {
        if (g_ItemFieldByteFlags[selector])
            value &= 0xff;
        return value;
    }
    return 0;
}
