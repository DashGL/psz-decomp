// FUN_020710a4 - readable. matched: src/arm9/FUN_020710a4.c
/* Apply one frame of random fixed-point camera shake offset to a target position and tick timer. */
#include <psz_gameplay_v5.h>

s32 FieldCam_ApplyShakeOffset(FieldCamera *cam, VecFx32 *target_pos)
{
    fx32 shake_mag;
    VecFx32 jitter;

    if (cam->shake_frames > 0) {
        s32 sample;

        shake_mag = GP5_FX32_MUL(cam->distance, FIELD_CAM_SHAKE_SCALE);
        shake_mag = GP5_FX32_MUL(shake_mag, cam->shake_amp);
        sample = FX32_HALF - FieldCam_RandShakeSample();
        jitter.x = GP5_FX32_MUL(shake_mag, sample);
        sample = FX32_HALF - FieldCam_RandShakeSample();
        jitter.y = GP5_FX32_MUL(shake_mag, sample);
        sample = FX32_HALF - FieldCam_RandShakeSample();
        jitter.z = GP5_FX32_MUL(shake_mag, sample);
        VEC_Add(target_pos, &jitter, target_pos);
        cam->shake_frames--;
        return 1;
    }
    return 0;
}
