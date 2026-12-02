// FUN_020427a4 - readable. matched: src/arm9/FUN_020427a4.c
/* Advance stage event and enemy managers, then schedule the next active enemy AI attack token. */
#include <psz_stage_v5.h>

void EnemyAiSched_TickV5(EnemyAiSchedV5 *sched)
{
    void *enemy_mgr;

    StageEventMgr_TickV5(g_StageEventMgrV5);
    EnemyMgr_TickAllV5(g_StageEnemyMgrV5);
    sched->tick_count++;
    EnemyAiSched_ClearFlagsV5(sched);

    enemy_mgr = g_StageEnemyMgrV5;
    if (EnemyMgr_IsCombatActiveV5(enemy_mgr)) {
        s32 active_slots[AI_SCHED_SLOTS];
        s32 active_count = 0;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < AI_SCHED_SLOTS; slot_idx++) {
            EnemyStatusHostV5 *enemy = EnemyMgr_GetSlotActorV5(enemy_mgr, slot_idx);
            if (enemy) {
                s32 buff_state = StatusComp_GetBuffLevelV5(enemy->status_comp);
                if (buff_state != STAGE_V5_HANDLE_NONE && buff_state != 1)
                    active_slots[active_count++] = slot_idx;
            }
        }
        if (active_count > 0) {
            u32 period = ((AI_SCHED_PERIOD_MUL * (AI_SCHED_SLOTS - active_count)) >> 3) + AI_SCHED_BASE_PERIOD;
            u32 rem = sched->tick_count % (period * STAGE_V5_U32(active_count));
            u32 chosen = rem / period;
            if (STAGE_V5_ZERO_EQ_BOOL(rem - chosen * period))
                sched->slot_ready[active_slots[chosen]] = 1;
        }
    }
}
