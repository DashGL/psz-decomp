// FUN_0209edf0 - readable. matched: src/arm9/FUN_0209edf0.c
/* Tick the preset scheduler's 72 cooldowns and 3 delayed slots, randomly activating a pending preset or emitting voice. */
#include "psz_game_v10.h"

void PresetScheduler_Tick(G10PresetSched *sched)
{
    int idx, entity_id, slot_idx;
    u32 pending_count, clear_idx, choice;
    u64 lcg_val;

    for (idx = 0; idx < G10_PRESET_COOLDOWN_COUNT; ++idx) {
        if (sched->cooldowns[idx] > 0)
            --sched->cooldowns[idx];
    }
    for (idx = 0; idx < G10_PRESET_QUEUE_SLOTS; ++idx) {
        if (G10_PresetIsValid(&sched->queue[idx].entry)) {
            if (--sched->queue[idx].timer <= 0) {
                G10_PresetEnqueue(sched, &sched->queue[idx].entry);
                G10_PresetClearEntry(&sched->queue[idx].entry);
                sched->queue[idx].timer = 0;
            }
        }
    }
    switch (sched->state) {
    case 0:
        if (--sched->timer <= 0) {
            sched->timer = G10_PRESET_POLL_INTERVAL;
            pending_count = G10_PresetCountPending(sched);
            if (pending_count) {
                lcg_val = G10_LcgState64[1] * G10_LcgState64[0] + G10_LcgState64[2];
                G10_LcgState64[0] = lcg_val;
                if (pending_count)
                    lcg_val = (lcg_val >> 32) * pending_count;
                choice = G10_AS_U32(lcg_val >> 32);
                G10_PresetCopyEntry(sched, &sched->cand[choice]);
                for (clear_idx = 0; clear_idx < pending_count; ++clear_idx)
                    G10_PresetClearEntry(&sched->cand[clear_idx]);
                if (G10_PresetCanActivate(sched, sched))
                    sched->state = 1;
            }
        }
        break;
    case 2:
        if (sched->ctx && G10_PresetIsValid(sched)) {
            entity_id = sched->cur.id;
            slot_idx = G10_AiMgrLookupEntityIdx(G10_AiMgrGetInstance(), entity_id);
            G10_PresetEmitVoiceLine(slot_idx, G10_PresetMsgTable[entity_id][sched->cur.sub - 1], sched->ctx);
        }
        if (sched->cur.sub != G10_PRESET_EXEMPT_SUB_ID) {
            slot_idx = G10_PresetFindCooldownIdx(sched, sched);
            if (slot_idx >= 0 && slot_idx < G10_PRESET_COOLDOWN_COUNT)
                sched->cooldowns[slot_idx] = G10_PRESET_COOLDOWN_FRAMES;
        }
        sched->timer = G10_PRESET_POST_WAIT_FRAMES;
        sched->state = 3;
        break;
    case 3:
        if (--sched->timer <= 0) {
            sched->state = 0;
            sched->timer = G10_PRESET_POLL_INTERVAL;
        }
        break;
    }
}
