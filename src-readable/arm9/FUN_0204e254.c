// FUN_0204e254 - readable. matched: src/arm9/FUN_0204e254.c
/* Resolve a party actor by ID and apply a validated status effect type, scaled level, and duration. */
#include <psz_stage_v4.h>

void BattleActor_ApplyStatusEffect(s32 actor_id, s32 status_type, s32 raw_tier, s32 duration)
{
    void *slot = PartyActorMgr_GetSlotV4(g_PartyActorMgrV4, actor_id);
    if (slot) {
        BattleActorObjV4 *actor = PartyActorMgr_ResolveObjV4(slot);
        if (actor) {
            u8 *timers = actor->status_timers;
            if (timers) {
                s32 level = STAGE_V4_STATUS_LEVEL(raw_tier);
                if (status_type > STAGE_V4_HANDLE_NONE && status_type < BATTLE_STATUS_TYPE_COUNT
                    && level > 0 && level <= BATTLE_STATUS_LEVEL_MAX && duration >= 0) {
                    BattleStatusRecV4 status_rec;
                    StatusTimers_ExportStateV4(timers, &status_rec);
                    status_rec.status_type = status_type;
                    status_rec.status_level = level;
                    status_rec.amount = duration;
                    StatusTimers_ImportStateV4(timers, &status_rec);
                }
            }
        }
    }
}
