// FUN_020aad48 - readable. matched: src/arm9/FUN_020aad48.c
/* Initialize all boss tentacle segment parameters across both sides, allocate four handles, and sync segments. */
#include <psz_ui_v5.h>

void BossTentacle_InitSegments(BossTentacleObj *boss)
{
    s32 seg_idx, side_idx;

    for (side_idx = 0; side_idx < BOSS_TENTACLE_SIDE_COUNT; ++side_idx) {
        for (seg_idx = 0; seg_idx < BOSS_TENTACLE_SEG_COUNT; ++seg_idx) {
            boss->radius_tbl[side_idx][seg_idx] = BOSS_TENTACLE_RADIUS_INIT;
            boss->arc_tbl[side_idx][seg_idx] = BOSS_TENTACLE_ARC_INIT;
            boss->active_tbl[side_idx][seg_idx] = 1;
            boss->phase_tbl[side_idx][seg_idx] = 0;
            BossTentacle_ResetSegment(boss, side_idx, seg_idx);
        }
        boss->radius_tbl[side_idx][3] = BOSS_TENTACLE_RADIUS_INIT;
        boss->arc_tbl[side_idx][3] = BOSS_TENTACLE_ARC_INIT;
        boss->active_tbl[side_idx][3] = 1;
    }
    boss->handles[0] = BossSegment_AllocHandle(boss->sub_ctrl, boss->radius_tbl[0][0], boss->base_yaw, boss->arc_tbl[0][0], boss->active_tbl[0][0], 0);
    boss->handles[1] = BossSegment_AllocHandle(boss->sub_ctrl, boss->radius_tbl[0][1], boss->base_yaw, boss->arc_tbl[0][1], boss->active_tbl[0][1], 1);
    boss->handles[2] = BossSegment_AllocHandle(boss->sub_ctrl, boss->radius_tbl[0][2], boss->base_yaw, boss->arc_tbl[0][2], boss->active_tbl[0][2], 2);
    boss->handles[3] = BossSegment_AllocHandle(boss->sub_ctrl, BOSS_TENTACLE_CORE_RADIUS, boss->base_yaw, BOSS_TENTACLE_CORE_ARC, 1, 3);
    BossTentacle_SyncSegments(boss);
}
