// FUN_02049ef0 - readable. matched: src/arm9/FUN_02049ef0.c
/* Write packed X/Y and Z 16-bit components to the Nintendo DS Geometry Engine MTX_SCALE FIFO. */
#include <psz_stage_v4.h>

void GxFifo_WriteScaleCmd(u32 sx, u32 sy, u32 sz)
{
    GX_WRITE_MTX_SCALE_V4(sx, sy, sz);
}
