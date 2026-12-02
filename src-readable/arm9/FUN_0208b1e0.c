// FUN_0208b1e0 - readable. matched: src/arm9/FUN_0208b1e0.c
/* Return whether an item descriptor belongs to an inspectable equipment or special consumable class. */
#include <psz_ui_v4.h>

s32 ItemClass_IsInspectableItem(void *ctx, const ItemHeader4 *item_desc)
{
    ItemHeader4 desc_copy;

    switch (item_desc->bytes[0]) {
    case 0:
    case 1:
        return 1;
    case 3:
        desc_copy = *item_desc;
        if (ItemInfo_IsSpecialInspectable(&desc_copy, 1))
            return 1;
        break;
    }
    return 0;
}
