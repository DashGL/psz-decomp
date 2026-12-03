// FUN_0201985c - readable. matched: src/arm9/FUN_0201985c.c
/* Lazily compute and return the cached inverse G3D global camera matrix. */
#include <psz_sdk_arm_v2.h>

MtxFx43 *NNS_G3dGlbGetInvW(void)
{
    if (!(g_NnsG3dGlb.flag & NNS_G3D_GLB_FLAG_INV_W_VALID)) {
        MTX_Inverse43(&g_NnsG3dGlbCameraMtx, &g_NnsG3dGlbInvCameraMtx);
        g_NnsG3dGlb.flag |= NNS_G3D_GLB_FLAG_INV_W_VALID;
    }
    return &g_NnsG3dGlbInvCameraMtx;
}
