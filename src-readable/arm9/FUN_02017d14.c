// FUN_02017d14 - readable. matched: src/arm9/FUN_02017d14.c
/* Initialize a 2D character canvas configured for linear BG tile rendering. */
#include <psz_sdk_arm_v2.h>

NnsV2G2dCharCanvas *NNS_G2dCharCanvasInitForBG(NnsV2G2dCharCanvas *canvas, void *char_base, s32 area_w, s32 area_h, u32 dst_bpp)
{
    return NNSi_G2dCharCanvasInitCommon(canvas, char_base, area_w, area_h, dst_bpp, g_NnsG2dBGCharDrawFn, area_w);
}
