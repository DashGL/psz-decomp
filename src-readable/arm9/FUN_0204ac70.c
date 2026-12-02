// FUN_0204ac70 - readable. matched: src/arm9/FUN_0204ac70.c
/* Compute and cache the scaled XZ squared distance between the active camera and the leader actor. */
#include <psz_stage_v5.h>

void FxMgr_UpdateCamPlayerDistV5(FxDistCacheV5 *cache)
{
    VecFx32 cam_pos;
    VecFx32 player_pos;
    FxZoneMgrV5 *zone_mgr;

    STAGE_V5_ZERO_BYTES(&cam_pos, sizeof(cam_pos));
    STAGE_V5_ZERO_BYTES(&player_pos, sizeof(player_pos));
    zone_mgr = FX_V5_GET_ZONE_MGR();
    if (zone_mgr) {
        FxCamObjV5 *cam = zone_mgr->cams[zone_mgr->active_idx];
        if (cam) {
            VecFx32 eye_copy = cam->eye_pos;
            VecFx32_CopyRawV5(&cam_pos, &eye_copy);
        }
    }
    {
        u32 leader_id = PartyMgr_GetLeaderIdV5();
        if (ActorId_IsPlayerV5(leader_id)) {
            PlayerActorV5 *leader = BattleActor_FindByIdV5(leader_id);
            if (leader)
                VecFx32_CopyRawV5(&player_pos, &leader->root_pos);
        }
    }
    {
        s32 dx = FX_V5_VOL_X_DIFF(cam_pos, player_pos);
        s32 dz = cam_pos.z - player_pos.z;
        s32 dist_sq;
        if (dx < 0)
            dx *= -1;
        if (dz < 0)
            dz *= -1;
        dist_sq = (dx >> FX_V5_DIST_SHIFT) * (dx >> FX_V5_DIST_SHIFT)
            + (dz >> FX_V5_DIST_SHIFT) * (dz >> FX_V5_DIST_SHIFT);
        cache->scaled_dist = Arm_DivS32V5(dist_sq * 5, 10);
    }
}
