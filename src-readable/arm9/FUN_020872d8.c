// FUN_020872d8 - readable. matched: src/arm9/FUN_020872d8.c
/* Construct a character save profile, initializing name buffers, 2x3 action palette slots, and flags. */
#include <psz_gameplay_v5.h>

CharSaveProfile *CharSave_Ctor(CharSaveProfile *profile)
{
    PaletteSlotPair *pal_cur;
    s32 slot_idx, bank_idx;

    CharName_Init(profile->name_a);
    CharName_Init(profile->name_b);
    profile->cleared_flag = 0;
    profile->capacity_val = CHAR_SAVE_DEFAULT_CAPACITY;
    crt_clear(profile->flags_pair, 2);
    profile->play_counter = 0;
    profile->meseta = 0;
    pal_cur = &profile->palette_slots[0][0];
    do {
        pal_cur->state = 0;
        pal_cur->action_id = PALETTE_SLOT_EMPTY;
        pal_cur++;
    } while (pal_cur < &profile->palette_slots[PALETTE_BANK_COUNT][0]);
    for (bank_idx = 0; bank_idx < PALETTE_BANK_COUNT; bank_idx++) {
        for (slot_idx = 0; slot_idx < PALETTE_SLOTS_PER_BANK; slot_idx++) {
            profile->palette_slots[bank_idx][slot_idx].state = 0;
            profile->palette_slots[bank_idx][slot_idx].action_id = PALETTE_SLOT_EMPTY;
        }
    }
    profile->quest_byte_c = 0;
    profile->quest_byte_d = 0;
    profile->quest_byte_e = 0;
    profile->quest_byte_f = 0;
    profile->quest_byte_g = 0;
    profile->quest_byte_h = 0;
    profile->quest_byte_i = 0;
    profile->quest_byte_j = 0;
    CharSave_InitQuestFlags(&profile->quest_flags_a);
    return profile;
}
