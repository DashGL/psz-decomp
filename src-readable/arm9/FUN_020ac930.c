// FUN_020ac930 - readable. matched: src/arm9/FUN_020ac930.c
/* Return the equipped Mag slot index from the global player equipment bag. */
#include <psz_shop_ui.h>

int EquipBag_GetActiveMagSlot(void)
{
    return EquipBag_FindMagSlot(EquipBag_GetGlobal());
}
