// FUN_0204b748 - readable. matched: src/arm9/FUN_0204b748.c
/* Tick an effect node's fade-in, visibility/culling, animation completion, and fade-out lifecycle. */
#include "psz_arm9_final_b.h"

int EffectNode_UpdateLifecycle(char *fx)
{
    int finished = 0;

    if (FB_LP_PTR(fx, 48)) {
        int culled = finished;

        if (!FbEntity_IsLocalOwner(FB_LP_U32(fx, 232)) &&
            FB_S8_AT(fx, 252) != 11 &&
            FB_S8_AT(fx, 252) != 12 &&
            FB_S8_AT(fx, 252) != 3)
            culled = FbFx_IsCulledByCamera(fx);

        if (FB_S32_AT(fx, 184) < FB_S32_AT(fx, 176)) {
            if (!FB_S32_AT(fx, 184)) {
                FB_LP_U32(fx, 192) = FB_LP_U32(fx, 168);
                if (FB_S32_AT(fx, 192) < 0)
                    FB_LP_U32(fx, 192) = 31;
                FB_FX_VEC3_OFF(fx, 196) = FB_FX_VEC3_OFF(fx, 80);
            }
            if (FB_LP_U32(fx, 228) & 4)
                FB_LP_U32(fx, 168) = FbMath_DivSigned(FB_INT(FB_LP_U32(fx, 192) * FB_LP_U32(fx, 184)), FB_S32_AT(fx, 176));
            if (FB_LP_U32(fx, 228) & 16) {
                FbVec3U32 scaled;
                int denom = FB_S32_AT(fx, 176);
                u32 factor = FB_LP_U32(fx, 184);
                u32 sx = FbMath_DivSigned(FB_S32_AT(fx, 196), denom);
                u32 sy = FbMath_DivSigned(FB_S32_AT(fx, 200), denom);

                vec3_set(&scaled, factor * sx, factor * sy, factor * FB_U32(FbMath_DivSigned(FB_S32_AT(fx, 204), denom)));
                FB_FX_VEC3_OFF(fx, 80) = scaled;
            }
            FB_S32_AT(fx, 184)++;
        }

        {
            int visible = 1;

            if (FB_LP_U32(fx, 228) & 1)
                visible = 0;
            if (visible) {
                FbModel_SetTranslation3(FB_LP_PTR(fx, 48), FB_LP_U32(fx, 92), FB_LP_U32(fx, 96), FB_LP_U32(fx, 100));
                FbModel_SetScale3(FB_LP_PTR(fx, 48), FB_LP_U32(fx, 80), FB_LP_U32(fx, 84), FB_LP_U32(fx, 88));
                FB_FX_MAT33_AT(FB_LP_PTR(fx, 48), 144) = FB_FX_MAT33_AT(fx, 112);
                FbFx_ApplyAlpha(fx);
            }
        }

        {
            int done = 0;

            FB_LP_U32(fx, 148) += FB_LP_U32(fx, 76);
            if (FB_S32_AT(fx, 68) >= 0 && FB_S32_AT(fx, 68) < FB_S32_AT(fx, 148)) {
                FB_S32_AT(fx, 68) = -1;
                if (!(FB_LP_U32(fx, 228) & 0x40000u)) {
                    char *model_obj = FB_LP_PTR(fx, 48);

                    if (model_obj && FB_LP_U32(fx, 172) <= 1) {
                        int ch_idx;

                        for (ch_idx = 0; ch_idx < 5; ch_idx++) {
                            void *part = FbModel_GetAnimPartObj(model_obj, ch_idx);

                            if (part) {
                                FbAnimPart_Start(part);
                                FbAnimPart_SetSpeed(part, FB_LP_U32(fx, 76));
                            }
                        }
                    }
                }
                if (FB_S32_AT(fx, 156) >= 0 && FB_S32_AT(fx, 160) >= 0)
                    FbFx_PlayTriggerSfx(fx);
            }

            if (FB_S32_AT(fx, 72) >= 0 && FB_S32_AT(fx, 72) < FB_S32_AT(fx, 148))
                done = 1;

            {
                char *model_obj = FB_LP_PTR(fx, 48);

                if (model_obj && FB_S32_AT(fx, 68) < 0) {
                    int visible = 1;

                    if (FB_LP_U32(fx, 228) & 1)
                        visible = 0;
                    if (visible && !culled)
                        FB_LP_U32(model_obj, 24) |= 1;
                    else
                        FB_LP_U32(model_obj, 24) &= ~1u;
                }
            }

            {
                int loop_flag;

                if (FB_LP_U32(fx, 228) & 2)
                    loop_flag = 1;
                else
                    loop_flag = 0;
                if (FB_IS_ZERO(loop_flag) && FB_VOL_VOID_PTR_AT(fx, 48) && FB_LP_U32(fx, 172) <= 1) {
                    char *model_obj = FB_LP_PTR(fx, 48);
                    int total_ch = 0, ended_ch = 0, looping_ch = 0, ch_idx;

                    for (ch_idx = 0; ch_idx < 5; ch_idx++) {
                        if (FB_LP_U16_ARR(fx, 56, ch_idx) != 65535 && !(FB_LP_U32(fx, 228) & (1u << (ch_idx + 6)))) {
                            if (FbModel_IsAnimFinished(model_obj, ch_idx))
                                ended_ch++;
                            else if (FbModel_ResetBlend(model_obj, ch_idx))
                                looping_ch++;
                            total_ch++;
                        }
                    }
                    if (ended_ch > 0 && looping_ch > 0)
                        ended_ch += looping_ch;
                    if (total_ch < 1 || ended_ch >= total_ch)
                        done = 1;
                }
            }

            if (done) {
                if (FB_LP_U32(fx, 228) & 0x80000u) {
                    FbFx_AdvancePhase(fx, 5);
                    FB_S32_AT(fx, 72) = -1;
                    FB_LP_U32(fx, 228) &= ~0x80000u;
                    FB_LP_U32(fx, 228) &= ~2u;
                } else if (!(FB_LP_U32(fx, 228) & 8) && !(FB_LP_U32(fx, 228) & 32)) {
                    finished = 1;
                    FB_LP_U32(fx, 4) = 5;
                } else if (FB_S32_AT(fx, 188) < FB_S32_AT(fx, 180)) {
                    if (FB_LP_U32(fx, 228) & 8)
                        FB_LP_U32(fx, 168) = FbMath_DivSigned((FB_S32_AT(fx, 180) - FB_S32_AT(fx, 188)) * FB_S32_AT(fx, 192), FB_S32_AT(fx, 180));
                    if (FB_LP_U32(fx, 228) & 32) {
                        FbVec3U32 scaled;
                        int denom = FB_S32_AT(fx, 180);
                        int factor = denom - FB_S32_AT(fx, 188);
                        u32 sx = FbMath_DivSigned(FB_S32_AT(fx, 196), denom);
                        u32 sy = FbMath_DivSigned(FB_S32_AT(fx, 200), denom);

                        vec3_set(&scaled, factor * sx, factor * sy, factor * FB_U32(FbMath_DivSigned(FB_S32_AT(fx, 204), denom)));
                        FB_FX_VEC3_OFF(fx, 80) = scaled;
                    }
                    FB_S32_AT(fx, 188)++;
                } else {
                    finished = 1;
                    FB_LP_U32(fx, 4) = 5;
                }
            }
        }
    }
    return finished;
}
