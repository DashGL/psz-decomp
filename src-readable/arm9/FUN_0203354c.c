// FUN_0203354c - readable. matched: src/arm9/FUN_0203354c.c
/* Dispatch the pose action virtual callback for a party actor by ID (pose A slot 2 or pose B slot 6). */
#include <psz_stage_v4.h>

void PartyActor_TriggerPoseAction(u32 actor_id)
{
    void *slot = PartyActorMgr_GetSlotV4(g_PartyActorMgrV4, actor_id);
    StageV4PoseVtableObj *pose = PartyActor_GetPoseAV4(slot);
    if (pose) {
        STAGE_V4_CALL_POSE_VOID(pose, 2);
        return;
    }
    pose = PartyActor_GetPoseBV4(slot);
    if (pose)
        STAGE_V4_CALL_POSE_VOID(pose, 6);
}
