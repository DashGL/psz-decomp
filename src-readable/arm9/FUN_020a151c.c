// FUN_020a151c - readable. matched: src/arm9/FUN_020a151c.c
/* Increment the weapon-usage counter for the resolved table slot up to 9999. */
#include <psz_ui_v2.h>

void WeaponUsageLedger_IncByKind(s16 *usage_counts, s32 weapon_kind)
{
    s32 table_slot = SaveItem_FindTableIndex(weapon_kind);

    if (table_slot >= 0 && table_slot < WEAPON_USAGE_SLOT_COUNT &&
        usage_counts[table_slot] < PLAY_RECORD_COUNTER_MAX)
        usage_counts[table_slot]++;
}
