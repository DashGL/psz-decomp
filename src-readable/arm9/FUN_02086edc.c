// FUN_02086edc - readable. matched: src/arm9/FUN_02086edc.c
/* Reset a character save profile's inventory, quest flags, counters, capacity, and timestamp. */
#include <psz_gameplay_v5.h>

void CharSave_ResetProfile(CharSaveProfile *profile)
{
    s32 slot_idx;

    profile->cleared_flag = 0;
    CharSave_ResetStorage(profile->storage_a);
    for (slot_idx = 0; slot_idx < CHAR_SAVE_INV_SLOTS; slot_idx++)
        EquipSlot_Init(&profile->inv[slot_idx]);
    profile->meseta = 0;
    CharSave_InitQuestFlags(&profile->quest_flags_a);
    profile->score_a = 0;
    profile->score_b = 0;
    for (slot_idx = 0; slot_idx < 12; slot_idx++)
        profile->counters_u8[slot_idx] = 0;
    for (slot_idx = 0; slot_idx < 8; slot_idx++)
        profile->counters_s32[slot_idx] = 0;
    profile->summary_s16 = 0;
    profile->summary_bytes[0] = 0;
    profile->summary_bytes[1] = 0;
    profile->summary_bytes[2] = 0;
    profile->summary_bytes[3] = 0;
    profile->summary_bytes[4] = 0;
    profile->summary_bytes[5] = 0;
    profile->capacity_val = CHAR_SAVE_DEFAULT_CAPACITY;
    profile->play_counter = 0;
    CharSave_UpdateTimestamp(&profile->timestamp);
}
