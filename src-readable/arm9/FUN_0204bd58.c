// FUN_0204bd58 - readable. matched: src/arm9/FUN_0204bd58.c
/* Instantiate and bind the 3D model, initial transform, animations, and parent node attachment for an effect node. */
#include "psz_arm9_final_b.h"

void EffectNode_CreateModel(FbEffectModelObj *fx)
{
    void * const manager = g_FbPlayerMgrPtr;
    void *created = 0;
    void *part_or_anim;
    char *owner;
    int draw_layer, single_anim, ch_idx;

    if (manager) {
        draw_layer = fx->draw_layer;
        switch (fx->create_mode) {
        default:
        case 0:
            created = FbResMgr_CreateWorldModel(manager, fx->model_res_id, draw_layer, 0xffffu);
            fx->model = created;
            break;
        case 1:
            fx->model = FbResMgr_CreateAttachedModel(manager, fx->model_res_id, draw_layer, 0xffffu);
            created = fx->model;
            break;
        case 2:
            fx->model = FbResMgr_CreateCustomModel(manager, fx->model_res_id, 0, 0, draw_layer);
            break;
        }

        if (fx->model) {
            FbFxNode_SetPreDrawCb(fx->model, FB_FN_PTR(FbFxModel_PreDrawCb));
            FbFxNode_SetPreDrawCtx(fx->model, fx);
        }

        if (fx->model && created) {
            FbModel_SetTranslation3(fx->model, fx->pos_x, fx->pos_y, fx->pos_z);
            FbModel_SetScale3(fx->model, fx->scale_x, fx->scale_y, fx->scale_z);
            FB_FX_MAT33_AT(fx->model, 0x90) = fx->rot_mtx;

            single_anim = 0;
            {
                FbWeaponKey4 key_a = fx->equip_key;

                if (FbWeaponKey_HasSubType(&key_a, 0)) {
                    FbWeaponKey4 key_b = fx->equip_key;

                    if (FbWeaponKey_IsCategory(&key_b, 17))
                        single_anim = 1;
                }
            }

            if (single_anim) {
                if (fx->anim_ids[0] != 0xffffu) {
                    FbResMgr_BindAnim(manager, created, fx->anim_ids[0]);
                    if (!FB_ENUM_BOOL(fx->fx_flags & 2))
                        FbResMgr_SetAnimOnce(manager, created, fx->anim_ids[0], 0xffffu);
                }
            } else {
                for (ch_idx = 0; ch_idx < 5; ch_idx++) {
                    if (fx->anim_ids[ch_idx] != 0xffffu) {
                        FbResMgr_BindAnim(manager, created, fx->anim_ids[ch_idx]);
                        if (!FB_ENUM_BOOL(fx->fx_flags & 2))
                            FbResMgr_SetAnimOnce(manager, created, fx->anim_ids[ch_idx], 0xffffu);
                    }
                }
            }

            if (fx->attach_node != ~0u && fx->create_mode == 1) {
                part_or_anim = fx->model;
                owner = FbEntity_LookupById(fx->owner_id);
                if (owner)
                    FbModel_AttachToParentNode(part_or_anim, FB_LP_PTR(owner, 0x8c), FB_INT(fx->attach_node));
            }
            if (fx->start_delay >= 0)
                FB_LP_U32(fx->model, 0x18) &= ~1u;
            if (fx->start_delay > 0 || (fx->fx_flags & 0x40000u)) {
                for (ch_idx = 0; ch_idx < 5; ch_idx++) {
                    part_or_anim = FbModel_GetAnimPartObj(created, ch_idx);
                    if (part_or_anim)
                        FbAnimPart_Pause(part_or_anim);
                }
            }
        }
    }
}
