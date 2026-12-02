// FUN_02034720 - readable. matched: src/arm9/FUN_02034720.c
/* Instantiate up to two stage banner models from the area resolver handle table and mark them hidden. */
#include <psz_stage_v4.h>

void StageBanner_CreatePairModels(StageBannerModelV4 **out_models, void *area_key)
{
    void *res_mgr = g_ResMgrV4;
    u16 *handles = 0;
    void *resolver = g_StageAreaResolverV4;
    if (resolver)
        handles = StageObjectMgr_GetHandlesV4(resolver, area_key);
    if (res_mgr && handles) {
        u32 slot_idx;
        for (slot_idx = 0; slot_idx < STAGE_BANNER_SLOT_COUNT; slot_idx++) {
            u32 model_id = slot_idx < STAGE_BANNER_SLOT_COUNT ? handles[slot_idx] : STAGE_V4_U16_NONE;
            if (model_id != STAGE_V4_U16_NONE) {
                out_models[slot_idx] = ResMgr_CreateModelBV4(res_mgr, model_id, STAGE_BANNER_MODEL_KIND, STAGE_V4_U16_NONE);
                if (out_models[slot_idx])
                    out_models[slot_idx]->flags &= ~STAGE_MODEL_FLAG_ACTIVE;
            }
        }
    }
}
