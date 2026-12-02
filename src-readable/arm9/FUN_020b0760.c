// FUN_020b0760 - readable. matched: src/arm9/FUN_020b0760.c
/* Return 1 when the bounded player slot bit is set in the item's equipment flag word. */
#include <psz_ui_v2.h>

s32 EquipFlags_IsPlayerEquipped(u32 *equip_flags, u32 player_slot)
{
    if (player_slot < EQUIP_BAG_PLAYER_COUNT) {
        if (*equip_flags & (1u << (player_slot + EQUIP_BAG_PLAYER_BIT_SHIFT)))
            return 1;
        return 0;
    }
    return 0;
}
