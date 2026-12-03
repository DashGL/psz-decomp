// FUN_0201cf98 - readable. matched: src/arm9/FUN_0201cf98.c
/* Project a 3D world-space VecFx32 through the global camera and projection matrices to 2D screen coordinates. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dWorldPosToScrPos(const VecFx32 *world_pos, s32 *out_x, s32 *out_y)
{
    const MtxFx44 *proj = g_NnsV4G3dGlbProjMtx;
    VecFx32 view_pos;
    s32 clip_status, ndc_x, ndc_y, clip_w;
    s64 inv_w;
    s32 vp_x1, vp_y1, vp_x2, vp_y2;

    NITRO_V4_MtxMultVec43(world_pos, SDK_V4_PTR(g_NnsV4G3dGlbCamCmd), &view_pos);
    clip_w = SDK_V4_S32((SDK_V4_S64(view_pos.x) * proj->m[0][3] +
                         SDK_V4_S64(view_pos.y) * proj->m[1][3] +
                         SDK_V4_S64(view_pos.z) * proj->m[2][3]) >> FX32_SHIFT);
    clip_w += proj->m[3][3];
    NITRO_V4_FxSetInvAsync(clip_w);

    ndc_x = SDK_V4_S32((SDK_V4_S64(view_pos.x) * proj->m[0][0] +
                        SDK_V4_S64(view_pos.y) * proj->m[1][0] +
                        SDK_V4_S64(view_pos.z) * proj->m[2][0]) >> FX32_SHIFT);
    ndc_x += proj->m[3][0];
    ndc_y = SDK_V4_S32((SDK_V4_S64(view_pos.x) * proj->m[0][1] +
                        SDK_V4_S64(view_pos.y) * proj->m[1][1] +
                        SDK_V4_S64(view_pos.z) * proj->m[2][1]) >> FX32_SHIFT);
    ndc_y += proj->m[3][1];

    inv_w = NITRO_V4_FxGetInvResult64c();

    ndc_x = (SDK_V4_S32((inv_w * ndc_x + FX_DIV_ROUND_32) >> 32) + FX32_ONE) / 2;
    ndc_y = (SDK_V4_S32((inv_w * ndc_y + FX_DIV_ROUND_32) >> 32) + FX32_ONE) / 2;

    if (ndc_x < 0 || ndc_y < 0 || ndc_x > FX32_ONE || ndc_y > FX32_ONE)
        clip_status = -1;
    else
        clip_status = 0;

    NNS_V4_G3dGlbGetViewPort(&vp_x1, &vp_y1, &vp_x2, &vp_y2);
    {
        s32 vp_w = vp_x2 - vp_x1;
        s32 vp_h = vp_y2 - vp_y1;
        *out_x = vp_x1 + ((ndc_x * vp_w + FX32_HALF) >> FX32_SHIFT);
        *out_y = NNS_V4_G3D_SCREEN_MAX_Y - vp_y1 - ((ndc_y * vp_h + FX32_HALF) >> FX32_SHIFT);
    }
    return clip_status;
}
