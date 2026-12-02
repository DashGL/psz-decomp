// FUN_02037a24 - readable. matched: src/arm9/FUN_02037a24.c
/* Spawn the active room's land model from SceneLandManager, position it, and attach TA. */
#include <psz_resmgr.h>

extern ResMgr *g_ResMgr;
extern SceneLandIds *g_SceneLandIds;
extern VecFx32 g_DefaultLandModelPos;

void LandModelHolder_SpawnLand(LandModelHolder *holder)
{
    ResMgr *res_mgr = g_ResMgr;

    if (res_mgr) {
        SceneLandIds *land = g_SceneLandIds;
        if (land) {
            ResModelObj *obj = ResMgr_CreateModelB(res_mgr, land->land_mdl_id, 1, RESMGR_HANDLE_NONE);
            holder->model = obj;
            if (obj) {
                obj->draw_flags |= RESMGR_MODEL_VISIBLE_BIT;
                {
                    ResModelObj *dst = holder->model;
                    dst->pos.x = g_DefaultLandModelPos.x;
                    dst->pos.y = g_DefaultLandModelPos.y;
                    dst->pos.z = g_DefaultLandModelPos.z;
                }
                if (land->land_ta_id != RESMGR_HANDLE_NONE)
                    ResMgr_AttachAnimByHandle(res_mgr, holder->model, land->land_ta_id);
            }
        }
    }
}
