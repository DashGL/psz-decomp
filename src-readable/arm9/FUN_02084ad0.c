// FUN_02084ad0 - readable. matched: src/arm9/FUN_02084ad0.c
/* Look up the 10-byte set bonus table entry matching a weapon and armor pair. */
#include <psz_save.h>

extern SetBonusEntry g_SetBonusTable[];
extern SetBonusEntry g_EmptySetBonus;

SetBonusEntry *SaveItem_GetWeaponArmorSetBonus(const void *weapon_item, const void *armor_item)
{
    WeaponSetRecord *weapon_rec = ItemParam_GetWeaponSetRec(weapon_item);
    ArmorSetRecord *armor_rec = ItemParam_GetArmorSetRec(armor_item);

    if (weapon_rec && armor_rec) {
        s32 set_id = weapon_rec->set_id;

        if (set_id == armor_rec->set_id) {
            s32 entry_idx = set_id - 1;

            if (entry_idx >= 0 && entry_idx < SET_BONUS_COUNT)
                return &g_SetBonusTable[entry_idx];
        }
    }
    return &g_EmptySetBonus;
}
