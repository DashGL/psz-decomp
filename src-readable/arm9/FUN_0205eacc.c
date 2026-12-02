// FUN_0205eacc - readable. matched: src/arm9/FUN_0205eacc.c
/* Build a 4x4 perspective matrix and optionally load it into the 3D projection matrix. */
#include <psz_nns_g3d.h>

void G3_PerspectiveW(fx32 fovy_sin, fx32 fovy_cos, fx32 aspect, fx32 near_z,
                     fx32 far_z, fx32 scale_w, s32 draw, MtxFx44 *out_mtx)
{
    MtxFx44 local_mtx;

    if (out_mtx == 0)
        out_mtx = &local_mtx;
    MTX_PerspectiveW(fovy_sin, fovy_cos, aspect, near_z, far_z, scale_w, out_mtx);
    if (draw == 0)
        return;
    NNS3D_REG_MTX_MODE = G3_MTXMODE_PROJECTION;
    G3_LoadMtx44(out_mtx);
}
