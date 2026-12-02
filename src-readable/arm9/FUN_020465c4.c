// FUN_020465c4 - readable. matched: src/arm9/FUN_020465c4.c
/* Check whether a 4-byte item key and resolved variant ID match an entry in a special weapon table. */
#include <psz_stage_v5.h>

s32 WeaponArchive_IsSpecialItemV5(void *archive_ctx, s32 table_kind, WeaponKey4V5 *item_key)
{
    s32 found = 0;
    u8 *table_ptr;
    s32 entry_count;
    WeaponKey4V5 key_copy;

    switch (table_kind) {
    case 0:
        table_ptr = g_WeaponSpecialTable0V5;
        entry_count = g_WeaponSpecialCountsV5[0];
        break;
    case 1:
        table_ptr = g_WeaponSpecialTable1V5;
        entry_count = g_WeaponSpecialCountsV5[1];
        break;
    case 2:
        table_ptr = g_WeaponSpecialTable2V5;
        entry_count = g_WeaponSpecialCountsV5[2];
        break;
    default:
        table_ptr = 0;
        entry_count = 0;
        break;
    }

    key_copy = *item_key;
    {
        s32 variant_id = WeaponItem_GetVariantIdV5(archive_ctx, &key_copy);
        if (table_ptr) {
            s32 entry_idx;
            for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
                u8 *row = table_ptr + 4 * entry_idx;
                if (row[0] == key_copy.bytes[0]
                    && row[1] == key_copy.bytes[1]
                    && row[3] == key_copy.bytes[3]
                    && variant_id == row[2]) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}
