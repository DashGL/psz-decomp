// FUN_02084284 - readable. matched: src/arm9/FUN_02084284.c
/* Copy desired eye/target vectors into current state, compute yaw, and rebuild basis. */
#include <psz_save.h>

void AreaCamera_SyncVectors(AreaCamera *cam)
{
    cam->cur_target.x = cam->desired_target.x;
    cam->cur_target.y = cam->desired_target.y;
    cam->cur_target.z = cam->desired_target.z;
    cam->cur_eye.x = cam->desired_eye.x;
    cam->cur_eye.y = cam->desired_eye.y;
    cam->cur_eye.z = cam->desired_eye.z;
    cam->yaw = FX_Atan2Idx(cam->cur_target.x - cam->cur_eye.x, cam->cur_target.z - cam->cur_eye.z);
    AreaCamera_ApplyBasis(cam);
}
