// FUN_02033594 - readable. matched: src/arm9/FUN_02033594.c
/* Query a party actor's world position via its active pose interface (pose A slot 3 or pose B slot 7). */
#include <psz_stage_v4.h>

s32 PartyActor_QueryPosePosition(VecFx32 *out_pos, u32 actor_id)
{
    if (PartyActor_IsValidIdV4(actor_id)) {
        void *slot = PartyActorMgr_GetSlotV4(g_PartyActorMgrV4, actor_id);
        if (slot) {
            StageV4PoseVtableObj *pose = PartyActor_GetPoseAV4(slot);
            if (pose) {
                VecFx32 pos_a;
                STAGE_V4_CALL_POSE_VEC(pose, 3, &pos_a);
                *out_pos = pos_a;
                return 1;
            }
            pose = PartyActor_GetPoseBV4(slot);
            if (pose) {
                VecFx32 pos_b;
                STAGE_V4_CALL_POSE_VEC(pose, 7, &pos_b);
                *out_pos = pos_b;
                return 1;
            }
        }
    }
    return 0;
}
