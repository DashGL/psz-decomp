// FUN_02077680 - readable. matched: src/arm9/FUN_02077680.c
/* Return a field chest's popup anchor Y height based on whether the chest is open or closed. */
#include <psz_gameplay_v4.h>

s32 FieldChestObj_GetPopupHeight(FieldChestObj *chest)
{
    if (Gp4_FieldChestIsOpen(chest)) {
        VecFx32 open_pos = chest->pos;
        return open_pos.y + FIELD_CHEST_HEIGHT_OPEN;
    } else {
        VecFx32 closed_pos = chest->pos;
        return closed_pos.y + FIELD_CHEST_HEIGHT_CLOSED;
    }
}
