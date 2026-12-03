// FUN_0204ca60 - readable. matched: src/arm9/FUN_0204ca60.c
/* Update a weapon effect model: initialize texture/slicer bindings, clamp end-of-anim states, and step cooldowns. */
#define FB_SELF_0204CA60
#include "psz_arm9_final_b.h"

int WeaponFx_Update(char *weapon_fx)
{
    int base_status = FbFxNode_TickBase(weapon_fx);
    FbWeaponKey4 key_b, key_c, key_d, key_a;
    void *anim_part;
    char *model_obj;

    if (!base_status) {
        if (!(FB_LP_U32(weapon_fx, 256) & 1) && FB_LP_PTR(weapon_fx, 48)) {
            key_a = *(FbWeaponKey4 *)FB_ADD_BYTES(weapon_fx, 264);
            if (!FbWeaponKey_IsCategory(&key_a, 17)) {
                if (!FbWeapon_HasActiveAnim(FB_LP_U32(weapon_fx, 232), 0, FB_ADD_BYTES(weapon_fx, 264)) && FB_LP_PTR(weapon_fx, 48)) {
                    anim_part = FbModel_GetAnimPartObj(FB_LP_PTR(weapon_fx, 48), 0);
                    if (anim_part) {
                        FbAnimPart_SetFrame(anim_part, 0);
                        FbAnimPart_Pause(anim_part);
                    }
                }
                anim_part = FB_LP_PTR(FB_LP_PTR(weapon_fx, 48), 28);
                if (anim_part)
                    FbG3d_SetRenderAttr(anim_part, 0, 45);
                key_b = *(FbWeaponKey4 *)FB_ADD_BYTES(weapon_fx, 208);
                FbWeapon_BindTexSetA(FB_LP_U32(weapon_fx, 232), &key_b, FB_LP_U32(weapon_fx, 260));
            } else {
                key_c = *(FbWeaponKey4 *)FB_ADD_BYTES(weapon_fx, 208);
                FbWeapon_BindTexSetB(FB_LP_U32(weapon_fx, 232), &key_c);
            }
            FB_LP_U32(weapon_fx, 256) |= 1;
        }
        key_d = *(FbWeaponKey4 *)FB_ADD_BYTES(weapon_fx, 264);
        if (FbWeaponKey_IsCategory(&key_d, 17) && !FB_LP_U32(weapon_fx, 284) && FB_LP_PTR(weapon_fx, 48)) {
            FB_LP_PTR(weapon_fx, 284) = FbSlicer_CreateSub(weapon_fx, FB_ADD_BYTES(weapon_fx, 52));
            FbFxNode_SetPreDrawCb(FB_LP_PTR(weapon_fx, 48), FB_FN_PTR(FbWeaponFx_DrawHook));
            FbFxNode_SetPreDrawCtx(FB_LP_PTR(weapon_fx, 48), weapon_fx);
        }
    }

    if (FB_LP_U32(weapon_fx, 256) & 2) {
        model_obj = FB_LP_PTR(weapon_fx, 48);
        if (model_obj && FbModel_IsAnimFinished(model_obj, 0)) {
            anim_part = FbModel_GetAnimPartObj(model_obj, 0);
            if (anim_part) {
                FbAnimPart_SetFrame(anim_part, FbAnimPart_GetLength(anim_part) - 1u);
                FbAnimPart_Pause(anim_part);
                FB_LP_U32(weapon_fx, 256) &= ~2u;
            }
        }
    }

    if (FB_INT(FB_LP_U32(weapon_fx, 288)) > 0) {
        FB_LP_U32(weapon_fx, 288) -= FB_LP_U32(weapon_fx, 76);
        if (FB_INT(FB_LP_U32(weapon_fx, 288)) <= 0)
            FbWeaponFx_OnCooldownDone(weapon_fx);
    }

    if ((FB_LP_U32(weapon_fx, 256) & 4) && FB_INT(FB_LP_U32(weapon_fx, 288)) <= 0) {
        if (FB_INT(FB_LP_U32(weapon_fx, 288)) > 0)
            FB_LP_U32(weapon_fx, 288) -= FB_LP_U32(weapon_fx, 76);
        else {
            model_obj = FB_LP_PTR(weapon_fx, 48);
            if (model_obj && FbModel_GetAnimFrame(model_obj, 0) < FB_INT(FB_LP_U32(weapon_fx, 76))) {
                anim_part = FbModel_GetAnimPartObj(model_obj, 0);
                if (anim_part) {
                    FbAnimPart_SetFrame(anim_part, 0);
                    FbAnimPart_Pause(anim_part);
                    FB_LP_U32(weapon_fx, 256) &= ~4u;
                }
            }
        }
    }
    return base_status;
}
