// FUN_02083df4 - readable. matched: src/arm9/FUN_02083df4.c
/* Capture the current area camera and rotated boss-relative eye/target endpoints into its keyframe. */
#include <psz_gameplay_v5.h>

void AreaCam_CaptureBossKeyframes(AreaCamera *cam)
{
    AreaCamKeyframe *kf = &cam->keyframe;
    MtxFx33 rot_mtx;
    s32 heading;
    VecFx32 end_eye, end_target, cur_eye, cur_target;

    kf->header = g_AreaCamKeyframeTag;
    vec3_copy(&cur_eye, &cam->eye);
    kf->start_eye = cur_eye;
    vec3_copy(&cur_target, &cam->target);
    kf->start_target = cur_target;
    {
        FieldEnemyActor *boss = FieldActor_GetBossActor(cam);
        VecFx32 *boss_pos;

        heading = boss->heading;
        boss_pos = &boss->pos;
        Mtx_RotY33(&rot_mtx, g_TrigSinCosTableUnk[(heading >> 4) * 2], g_TrigSinCosTableUnk[(heading >> 4) * 2 + 1]);
        end_eye.x = 20480;
        end_eye.y = 32768;
        end_eye.z = 40960;
        end_target.x = -12288;
        end_target.y = 14336;
        end_target.z = -4096;
        MTX_MultVec33(&end_eye, &rot_mtx, &end_eye);
        MTX_MultVec33(&end_target, &rot_mtx, &end_target);
        Vec3_AddInPlace(&end_eye, boss_pos);
        Vec3_AddInPlace(&end_target, boss_pos);
        kf->end_eye = end_eye;
        kf->end_target = end_target;
    }
}
