// FUN_020a8e8c - readable. matched: src/arm9/FUN_020a8e8c.c
/* Apply one of four grind modification operations (0=+3, 1=+5, 2=clear, 3=-10 clamped) to a special weapon. */
#include <psz_ui_v6.h>

s32 WeaponItem_ApplyGrindOp(WeaponGrindItem *item, u32 grind_op)
{
    s32 applied = 0;
    ItemCodeKey key_first = item->key;

    if (UiV6_ItemIsWeaponCategory(&key_first, ITEM_KIND_WEAPON)) {
        ItemCodeKey key_second = item->key;
        if (UiV6_ItemMatchesSubKind(&key_second, ITEM_SUBKIND_SPECIAL_WEAPON)) {
            switch (grind_op) {
            case WEAPON_GRIND_OP_ADD3:
                UiV6_WeaponAddGrind(item, 3);
                applied = 1;
                break;
            case WEAPON_GRIND_OP_ADD5:
                UiV6_WeaponAddGrind(item, 5);
                applied = 1;
                break;
            case WEAPON_GRIND_OP_CLEAR:
                item->grind.as_u32 &= WEAPON_GRIND_KEEP_MASK;
                applied = 1;
                break;
            case WEAPON_GRIND_OP_SUB10: {
                s32 grind_val = UIV6_EXTRACT_U7_AT25(item->grind.as_s32);
                if (grind_val >= WEAPON_GRIND_SUB_STEP)
                    grind_val -= WEAPON_GRIND_SUB_STEP;
                else
                    grind_val = 0;
                item->grind.as_u32 = (item->grind.as_u32 & WEAPON_GRIND_KEEP_MASK) |
                    (UIV6_TO_U32(grind_val) << WEAPON_GRIND_SHIFT);
                applied = 1;
                break;
            }
            }
        }
    }
    return applied;
}
