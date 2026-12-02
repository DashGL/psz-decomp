// FUN_0204bf3c - readable. matched: src/arm9/FUN_0204bf3c.c
/* Clear the active flag on an aura node's render model, destroy it via the resource manager, and null it. */
#include <psz_stage_v4.h>

void AuraFxBase_ReleaseModel(AuraFxBaseV4 *node)
{
    void *res_mgr = g_ResMgrV4;
    if (res_mgr) {
        TechEffectModelV4 *model = node->model_obj;
        if (model) {
            model->flags &= ~STAGE_MODEL_FLAG_ACTIVE;
            switch (node->model_kind) {
            default:
            case 0:
                ResMgr_DestroyModelV4(res_mgr, node->model_obj);
                break;
            case 1:
                ResMgr_DestroyModelV4(res_mgr, node->model_obj);
                break;
            case 2:
                ResMgr_DestroyModelV4(res_mgr, node->model_obj);
                break;
            }
            node->model_obj = 0;
        }
    }
}
