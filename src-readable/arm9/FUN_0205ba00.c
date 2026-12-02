// FUN_0205ba00 - readable. matched: src/arm9/FUN_0205ba00.c
/* NitroSDK MTX_LookAt: build a right-handed 4x3 camera view matrix from (camPos, camUp, target). */
#include <nitro_sdk.h>

void MTX_LookAt(const VecFx32 *camPos, const VecFx32 *camUp, const VecFx32 *target, MtxFx43 *mtx)
{
    VecFx32 look;
    VecFx32 right;
    VecFx32 up;

    look.x = camPos->x - target->x;
    look.y = camPos->y - target->y;
    look.z = camPos->z - target->z;
    VEC_Normalize(&look, &look);
    VEC_CrossProduct(camUp, &look, &right);
    VEC_Normalize(&right, &right);
    VEC_CrossProduct(&look, &right, &up);
    mtx->m[0][0] = right.x;
    mtx->m[0][1] = up.x;
    mtx->m[0][2] = look.x;
    mtx->m[1][0] = right.y;
    mtx->m[1][1] = up.y;
    mtx->m[1][2] = look.y;
    mtx->m[2][0] = right.z;
    mtx->m[2][1] = up.z;
    mtx->m[2][2] = look.z;
    mtx->m[3][0] = -VEC_DotProduct(camPos, &right);
    mtx->m[3][1] = -VEC_DotProduct(camPos, &up);
    mtx->m[3][2] = -VEC_DotProduct(camPos, &look);
}
