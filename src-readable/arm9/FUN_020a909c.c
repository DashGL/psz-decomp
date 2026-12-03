// FUN_020a909c - readable. matched: src/arm9/FUN_020a909c.c
/* Tick Mag auto-action timers across 6 trigger slots, roll activation probability, and execute the first triggered action. */
#include "psz_game_v10.h"

void MagAutoAction_Update(G10MagActionState *state)
{
    G10MagEquipWords equip;
    G10MagActionEntry entries[G10_MAG_ACTION_SLOTS];
    VecFx32 pos;
    int threshold = 0;
    G10MagPlayerActor *player;
    int category, rate_pct, trigger, idx, success;

    if (!G10_MagCanTick(state))
        return;
    player = G10_AS_MAG_PLAYER(G10_LocalPlayerActorPtr);
    if (!player)
        return;
    if (player->hp_ratio < G10_MAG_HP_ALERT_THRESHOLD)
        state->flags[2] = 1;
    equip = player->equip;
    category = (equip.words[2] & 0x0f00) >> 8;
    rate_pct = ((equip.words[1] & G10_AS_INT(0xfe000000)) >> 25) & 0x7f;
    for (idx = 0; idx < G10_MAG_ACTION_SLOTS; ++idx) {
        int action_id, cond_id;
        G10_MagGetActionEntry(&entries[idx], category, idx);
        action_id = entries[idx].action_id;
        cond_id = entries[idx].condition_id;
        trigger = 0;
        if (state->timers[idx] > 0)
            state->timers[idx] -= state->tick_delta;
        else if (action_id && cond_id >= 0 && state->flags[idx] && G10_MagCheckSlotReady(state, idx)) {
            threshold = entries[idx].rate_weight * rate_pct / G10_MAG_PERCENT_SCALE;
            if (G10_AS_U32(G10_RandRange(G10_MAG_PERCENT_SCALE)) < G10_AS_U32(threshold))
                trigger = 1;
            else if (G10_AS_U32(idx - 4) <= 1)
                G10_MagResetSlotTimer(state, &entries[idx], idx);
            else
                state->flags[idx] = 0;
        }
        if (trigger) {
            success = G10_MagExecuteAction(state, entries[idx].action_id, entries[idx].action_arg);
            if (success) {
                G10_MagNotifyTriggered();
                vec3_copy(&pos, &player->pos);
                G10_VfxSpawnAtPos(0, 22, &pos, -1);
            }
            if (G10_AS_U32(idx) <= 2) {
                state->flags[idx] = 0;
                break;
            }
            if (idx == 3 && !success)
                break;
            if (idx != 2)
                G10_MagResetSlotTimer(state, &entries[idx], idx);
            break;
        }
    }
}
