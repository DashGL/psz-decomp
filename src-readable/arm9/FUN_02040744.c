// FUN_02040744 - readable. matched: src/arm9/FUN_02040744.c
/* Derive yaw and pitch angles from an orbit camera's eye-to-target vector and apply them. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void OrbitCamera_SyncAnglesFromTargetV5(OrbitCameraCppV5 *cam)
{
    VecFx32 eye_copy;
    VecFx32 target_copy;
    VecFx32 flat_dir;

    vec3_copy(&eye_copy, &cam->eye_pos);
    vec3_copy(&target_copy, &cam->target_pos);
    VecFx32_SubV5(&flat_dir, &eye_copy, &target_copy);
    flat_dir.y = 0;
    VecFx32_NormalizeXZV5(&flat_dir);
    {
        u32 yaw_angle = FixedMath_AcosV5(flat_dir.z);
        if (flat_dir.x < 0)
            yaw_angle = STAGE_V5_U16(CAMERA_FULL_CIRCLE - yaw_angle);
        cam->SetYaw(yaw_angle);
    }

    {
        VecFx32 full_dir;
        VecFx32_SubV5(&full_dir, &eye_copy, &target_copy);
        VecFx32_NormalizeXZV5(&full_dir);
        cam->pitch = FixedMath_AsinV5(full_dir.y);
    }
}

#ifdef __cplusplus
}
#endif
