// FUN_02050ed0 - readable. matched: src/arm9/FUN_02050ed0.c
/* Roll weighted mission bonus counts and distribute them randomly across three buckets. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void FieldMissionCtrl_RollBonusCounts(FieldMissionCtrl *ctrl, s32 room_type)
{
    s32 buckets[MISSION_BONUS_BUCKET_COUNT];

    ctrl->target_room_x = -1;
    ctrl->target_room_y = -1;
    for (s32 slot_idx = 0; slot_idx < MISSION_COUNTER_SLOTS; slot_idx++)
        ctrl->counters[slot_idx] = 0;
    s32 weight_total = 0;
    for (s32 row_idx = 0; row_idx < MISSION_BONUS_WEIGHT_ROWS; row_idx++)
        weight_total += g_MissionBonusWeights[row_idx].weight;
    u32 roll = MissionCtrl_RandRange(ctrl, weight_total);
    s32 is_boss_room = (room_type == MISSION_ROOM_TYPE_BOSS);
    s32 bonus_total = 0;
    weight_total = 0;
    s32 is_restricted = (g_MissionRuleFlags[12] == 1);
    if (!is_restricted && !is_boss_room) {
        for (s32 row_idx = 0; row_idx < MISSION_BONUS_WEIGHT_ROWS; row_idx++) {
            bonus_total = g_MissionBonusWeights[row_idx].bonus_count;
            weight_total += g_MissionBonusWeights[row_idx].weight;
            if (roll < GP5_AS_U32(weight_total))
                break;
        }
    }
    for (s32 bucket_idx = 0; bucket_idx < MISSION_BONUS_BUCKET_COUNT; bucket_idx++)
        buckets[bucket_idx] = 0;
    for (s32 step = 0; step < bonus_total; step++)
        buckets[MissionCtrl_RandRange(ctrl, MISSION_BONUS_BUCKET_COUNT)]++;
    ctrl->counters[0] = buckets[0];
    ctrl->counters[1] = buckets[1];
    ctrl->counters[2] = buckets[2];
}

#ifdef __cplusplus
}
#endif
