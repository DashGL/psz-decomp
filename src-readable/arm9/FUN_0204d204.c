// FUN_0204d204 - readable. matched: src/arm9/FUN_0204d204.c
/* Load up to two combo trail bone-pair descriptors from the local player's combo data table. */
#include <psz_stage_v5.h>

void ComboTrail_LoadBonePairsV5(ComboTrailObjV5 *trail, s32 data_idx)
{
    PlayerActorV5 *local_player = PLAYER_V5_LOCAL_PLAYER();
    ComboTrailDataSrcV5 *src_data = 0;
    u32 large_buf[17];
    u32 small_buf[3];

    if (local_player && trail->owner_id == local_player->net_actor_id)
        src_data = PlayerActor_GetComboTrailDataV5(local_player, data_idx);
    if (src_data) {
        s32 pair_count = src_data->pair_count;
        s32 pair_idx;
        if (pair_count > FX_V5_TRAIL_PAIR_MAX)
            pair_count = FX_V5_TRAIL_PAIR_MAX;
        trail->state_zero = 0;
        for (pair_idx = 0; pair_idx < pair_count; pair_idx++) {
            if (ComboTrailData_GetLargeV5(src_data, pair_idx, large_buf)
                && ComboTrailData_GetSmallV5(src_data, pair_idx, small_buf)) {
                trail->pairs[pair_idx].a = small_buf[0];
                trail->pairs[pair_idx].b = small_buf[1];
                trail->vals[pair_idx] = large_buf[14];
            }
        }
    }
}
