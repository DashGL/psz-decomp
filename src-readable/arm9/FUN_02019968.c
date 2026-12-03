// FUN_02019968 - readable. matched: src/arm9/FUN_02019968.c
/* Unpack the four screen-space viewport bounds from the G3D global viewport register word. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dGlbGetViewPort(u32 *out_x1, u32 *out_y1, u32 *out_x2, u32 *out_y2)
{
    if (out_x1)
        *out_x1 = g_NnsG3dGlb.viewport & 255;
    if (out_y1)
        *out_y1 = (g_NnsG3dGlb.viewport >> 8) & 255;
    if (out_x2)
        *out_x2 = (g_NnsG3dGlb.viewport >> 16) & 255;
    if (out_y2)
        *out_y2 = (g_NnsG3dGlb.viewport >> 24) & 255;
}
