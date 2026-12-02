// FUN_020a13ec - readable. matched: src/arm9/FUN_020a13ec.c
/* Increment an enemy type's 15-bit kill counter (capped at 0x7fff) and total kill count. */
#include <psz_hud_sys.h>

void EnemyKillLedger_Increment(EnemyKillLedger *ledger, u32 enemy_idx)
{
    if (enemy_idx < ENEMY_KILL_SLOT_COUNT) {
        u16 raw_slot = EnemyKillLedger_ReadSlotRaw(ledger, enemy_idx);
        int cur_count = raw_slot & ENEMY_KILL_COUNT_MASK;
        if (cur_count < ENEMY_KILL_COUNT_MASK) {
            ledger->kill_slots[enemy_idx] &= ENEMY_KILL_FLAG_BIT;
            ledger->kill_slots[enemy_idx] |= Hud_NarrowU16(cur_count + 1) & ENEMY_KILL_COUNT_MASK;
            ledger->total_kills++;
        }
    }
}
