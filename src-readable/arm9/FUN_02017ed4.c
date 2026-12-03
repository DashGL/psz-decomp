// FUN_02017ed4 - readable. matched: src/arm9/FUN_02017ed4.c
/* Calculate the exact count of 1D-mapped hardware OBJs needed to cover a tile-sized canvas area. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G2dCharCanvasCalcRequiredOBJ1D(u32 tiles_w, u32 tiles_h)
{
    u32 full_cols = tiles_w >> 3;
    u32 full_rows = tiles_h >> 3;
    u32 rem_w_small = ((tiles_w & 2) >> 1) + (tiles_w & 1);
    u32 rem_w_mid = (tiles_w & 4) >> 2;
    u32 rem_h_small = ((tiles_h & 2) >> 1) + (tiles_h & 1);
    u32 rem_h_mid = (tiles_h & 4) >> 2;
    u32 obj_total = 0;

    obj_total += full_cols * full_rows;
    obj_total += full_rows * (rem_w_small * 2 + rem_w_mid);
    obj_total += full_cols * (rem_h_small * 2 + rem_h_mid);
    obj_total += (rem_w_small + rem_w_mid) * (rem_h_small + rem_h_mid);
    return obj_total;
}
