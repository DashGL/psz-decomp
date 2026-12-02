// FUN_0204d83c - readable. matched: src/arm9/FUN_0204d83c.c
/* Re-attach base and blend animations onto the weapon FX holder's owner model. */
#include <psz_stage_v3.h>

void WeaponFxHolder_Update(WeaponFxHolderV3 *holder)
{
    void *res_mgr = STAGE_V3_GET_RES_MGR();
    if (res_mgr) {
        AuraFxBaseV3 *owner = holder->owner;
        if (owner) {
            void *model = owner->model_obj;
            if (model) {
                ResMgr_AttachAnimByHandleV3(res_mgr, model, holder->base_anim_id);
                ResMgr_AttachBlendAnimV3(res_mgr, model, holder->base_anim_id, holder->blend_anim_id);
            }
        }
    }
}
