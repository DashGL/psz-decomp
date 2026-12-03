// FUN_020b7a8c - readable. matched: src/arm9/FUN_020b7a8c.c
/* Invoke actor pre-load hook, load its stage resource file, attach model, and set stage mode 8. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

void StageActor_LoadStageResource(UpperStageActor *actor)
{
    UpperStageActorMgr *stage_mgr;
    actor->on_pre_load();
    stage_mgr = g_StageActorMgr;
    if (stage_mgr) {
        s32 file_size = 0;
        actor->res_data = FsSync_LoadFileAligned(g_StageActorResPath, &file_size, UPPER_ACTOR_STAGE_RES_ALIGN);
        if (actor->res_data) {
            actor->res_handle = StageActor_RegisterRes(stage_mgr, actor->res_data, 0);
            actor->model_obj = StageActor_AttachModel(stage_mgr, actor->res_handle, 0, 0xffff);
        }
        if (actor->saved_mode == UPPER_ACTOR_STAGE_MODE_UNSET)
            actor->saved_mode = stage_mgr->stage_mode;
        stage_mgr->stage_mode = UPPER_ACTOR_STAGE_MODE_TARGET;
    }
}

#ifdef __cplusplus
}
#endif
