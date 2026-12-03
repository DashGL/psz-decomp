// FUN_020af680 - readable. matched: src/arm9/FUN_020af680.c
/* Update an orbiting 3D effect's scale, bind its completion callback, and advance its orbit rotation angle. */
#include <psz_ui_v7.h>

s32 EffectOrbit_Update(EffectOrbitObj *fx)
{
    s32 done_flag = EffectBase_Update(fx);

    if (!done_flag) {
        if (fx->comp && fx->cur_frame < fx->start_frame) {
            VecFx32 cur_scale = fx->scale_vec;
            VecFx32 next_scale;

            next_scale.x = cur_scale.x;
            next_scale.y = cur_scale.y;
            next_scale.z = FX32_ONE;
            fx->scale_vec = next_scale;
            EffectOrbit_SetScale(fx->comp, fx->scale_vec.x, fx->scale_vec.y, fx->scale_vec.z);
        }
        if (EffectBase_IsReadyForCb(fx) && fx->comp && !fx->callback_bound) {
            EffectComp_SetCallback(fx->comp, EffectOrbit_OnComplete);
            EffectComp_SetUserData(fx->comp, fx);
            fx->callback_bound = 1;
        }
        if (EffectBase_IsOrbitActive(fx) && fx->cur_frame >= fx->start_frame) {
            fx->orbit_angle = UIV7_SCALE_ROT_300(fx->elapsed_time, fx->frame_step);
            EffectBase_SyncTransform(fx);
        }
    }
    return done_flag;
}
