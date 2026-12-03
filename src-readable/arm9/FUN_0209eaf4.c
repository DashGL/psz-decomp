// FUN_0209eaf4 - readable. matched: src/arm9/FUN_0209eaf4.c
/* Check whether the living party leader is within 13 units of any active stage zone anchor point. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 StageZone_IsLeaderNearAnchor(StageZoneAnchorList *zone)
{
    ActionPlayerActor *leader_obj = UIV7_AS_PTR(ActionPlayerActor,
        PlayerSlot_GetActor(PlayerMgr_GetSlot(g_PlayerMgrInstance, Party_GetLeaderActorId())));

    if (leader_obj && PlayerActor_IsAlive(leader_obj)) {
        VecFx32 leader_pos = leader_obj->position;
        s32 pos_y;
        s32 pos_z;

        pos_z = UIV7_VOLATILE_S32(leader_pos.z);
        pos_y = UIV7_VOLATILE_S32(leader_pos.y);
        for (u32 idx = 0; idx < STAGE_ZONE_ANCHOR_SLOTS; idx++) {
            s32 diff_xyz = 1;
            s32 diff_xy = 1;
            s32 anc_x = zone->anchors[idx].x;

            if (anc_x == g_Vec3ZeroConst.x) {
                s32 anc_y = zone->anchors[idx].y;
                if (anc_y == g_Vec3ZeroConst.y)
                    diff_xy = 0;
            }
            if (!diff_xy) {
                s32 anc_z = zone->anchors[idx].z;
                if (anc_z == g_Vec3ZeroConst.z)
                    diff_xyz = 0;
            }
            if (diff_xyz) {
                s32 diff_z = pos_z - zone->anchors[idx].z;
                s32 diff_y = pos_y - zone->anchors[idx].y;
                s32 diff_x = leader_pos.x - zone->anchors[idx].x;
                VecFx32 sep_vec;

                sep_vec.x = diff_x;
                sep_vec.y = diff_y;
                sep_vec.z = diff_z;
                if (UiV7_VecMag(&sep_vec) < STAGE_ZONE_NEAR_DIST_FX)
                    return 1;
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
