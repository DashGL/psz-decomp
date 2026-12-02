// FUN_02033758 - readable. matched: src/arm9/FUN_02033758.c
/* Project a party actor's world position to 2D screen coordinates, or write (-1, -1) if unavailable. */
#include <psz_stage_col.h>

void StageActor_GetScreenPos(StageScreenCoord *out_coord, s32 actor_id)
{
    if (PartyActor_IsValidId(actor_id)) {
        void *actor_obj = PartyActorMgr_GetSlot(g_PartyActorMgr, actor_id);
        if (actor_obj) {
            StageActorPoseA *pose_a = PartyActor_GetPoseA(actor_obj);
            if (pose_a) {
                StageScreen_ProjectVec3(out_coord, &pose_a->pos);
                return;
            }
            {
                StageActorPoseB *pose_b = PartyActor_GetPoseB(actor_obj);
                if (pose_b) {
                    StageScreen_ProjectVec3(out_coord, &pose_b->pos);
                    return;
                }
            }
            pose_a = PartyActor_GetPoseC(actor_obj);
            if (pose_a) {
                StageScreen_ProjectVec3(out_coord, &pose_a->pos);
                return;
            }
        }
    }
    out_coord->x = -1;
    out_coord->y = -1;
}
