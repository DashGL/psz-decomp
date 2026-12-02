// FUN_0205cef4 - readable. matched: src/arm9/FUN_0205cef4.c
/* Set the sub-screen 2D background mode bits in REG_DB_DISPCNT. */
#include <psz_nns_g3d.h>

void GXS_SetGraphicsMode(u32 bg_mode)
{
    vu32 *sub_cnt = &NNS3D_REG_DISPCNT_SUB;

    *sub_cnt = (*sub_cnt & ~GX_DISPCNT_BGMODE_MASK) | bg_mode;
}
