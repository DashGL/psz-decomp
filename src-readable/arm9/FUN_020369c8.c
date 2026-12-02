// FUN_020369c8 - readable. matched: src/arm9/FUN_020369c8.c
/* Resolve a bone world position on a stage actor and submit an effect request to the FX queue. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageActor_SpawnEffectAtBoneV5(StageActorBoneCppV5 *actor, u32 fx_kind, u32 fx_id, u32 bone_slot)
{
    u32 xz_pair[2];
    VecFx32 spawn_pos;
    StageFxRequestV5 fx_req;
    void *bone_node = BoneMgr_FindBoneV5(BoneMgr_GetInstanceV5(), actor->bones[bone_slot].bone_id, 0);

    if (bone_node) {
        BoneNode_GetXZV5(bone_node, xz_pair);
        spawn_pos.x = xz_pair[0];
        spawn_pos.z = xz_pair[1];
    } else
        VecFx32_CopyRawV5(&spawn_pos, &actor->pos);
    actor->GetBoneHeight(bone_slot, &spawn_pos.y);

    fx_req.fx_id = STAGE_V5_SENTINEL_NONE;
    fx_req.fx_kind = 0;
    fx_req.duration = STAGE_FX_REQ_DEFAULT_DUR;
    fx_req.rot_x = 0;
    fx_req.rot_y = 0;
    fx_req.scale = STAGE_FX_REQ_SCALE;
    fx_req.duration = STAGE_FX_REQ_ACTIVE_DUR;
    fx_req.fx_id = fx_id;
    fx_req.fx_kind = fx_kind;
    VecFx32_CopyRawV5(&fx_req.pos, &spawn_pos);
    FxQueue_SubmitV5(FxQueue_GetInstanceV5(), &fx_req);
}

#ifdef __cplusplus
}
#endif
