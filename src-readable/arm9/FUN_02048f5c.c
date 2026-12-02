// FUN_02048f5c - readable. matched: src/arm9/FUN_02048f5c.c
/* Build a technique spawn request from source parameters and allocate the spawned FX object. */
#include <psz_stage_ext.h>

void *TechSpawnObj_CreateFromSrc(TechSpawnSource *spawn_src)
{
    TechSpawnReq req_buf;
    void *spawn_obj;
    StageExt_TechReqInitFromSrc(&req_buf, spawn_src);
    StageExt_TechReqSetupParams(&req_buf, req_buf.words[21]);
    StageExt_TechReqSetupRes(&req_buf, spawn_src->tech_id);
    spawn_obj = 0;
    if (req_buf.halfs[0] != STAGE_EXT_U16_NONE) {
        req_buf.words[16] = FX_SPAWN_DEFAULT_MODE;
        spawn_obj = psz_new(FX_SPAWN_ALLOC_SIZE);
        if (spawn_obj)
            spawn_obj = StageExt_TechSpawnObjCtor(spawn_obj);
        if (spawn_obj)
            StageExt_TechSpawnObjInit(spawn_obj, &req_buf, 0);
    }
    return spawn_obj;
}
