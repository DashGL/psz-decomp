// FUN_0206e1c8 - readable. matched: src/arm9/FUN_0206e1c8.c
/* Build staggered spawn delays, Fisher-Yates shuffle across active slots, and assign. */
#include <psz_field_ai.h>

void EnemyWaveMgr_AssignSpawnDelays(EnemyWaveMgr *wave_mgr)
{
    EnemyWaveSlotTable *slot_tbl = wave_mgr->slots;
    u32 active_count = 0;
    u32 delay_acc;
    u32 schedule[ENEMY_WAVE_SLOTS];
    u32 swap_tmp;
    s32 slot_idx = 0;
    s32 pick_idx;

    for (slot_idx = 0; slot_idx < ENEMY_WAVE_SLOTS; slot_idx++)
        if (slot_tbl->entries[slot_idx])
            active_count++;
    delay_acc = 0;
    for (slot_idx = 0; slot_idx < ENEMY_WAVE_SLOTS; slot_idx++) {
        schedule[slot_idx] = FIELD_NARROW_U16(delay_acc);
        delay_acc += FieldRand_Mod(ENEMY_WAVE_DELAY_SPREAD) + ENEMY_WAVE_DELAY_BASE;
    }
    for (slot_idx = 0; FIELD_LT_U32(slot_idx, active_count); slot_idx++) {
        pick_idx = FieldRand_Mod(active_count);
        swap_tmp = schedule[slot_idx];
        schedule[slot_idx] = schedule[pick_idx];
        schedule[pick_idx] = swap_tmp;
    }
    pick_idx = 0;
    for (slot_idx = 0; slot_idx < ENEMY_WAVE_SLOTS; slot_idx++)
        if (slot_tbl->entries[slot_idx])
            slot_tbl->spawn_delays[slot_idx] = FIELD_NARROW_U16(schedule[pick_idx++]);
}
