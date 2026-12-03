// FUN_0205eb28 - readable. matched: src/arm9/FUN_0205eb28.c
/* Multiply the current 3D matrix by a Y-axis rotation matrix via the MTX_MULT_3x3 FIFO port. */
#include "psz_nitro_arm_v4.h"

void G3_RotY(u32 sin_val, u32 cos_val)
{
    Vu32 *fifo_port = HW_REG_GXFIFO_MTX_MULT_3X3;
    *fifo_port = cos_val;
    *fifo_port = 0;
    *fifo_port = N4_NEG_U32(sin_val);
    *fifo_port = 0;
    *fifo_port = FX32_ONE;
    *fifo_port = 0;
    *fifo_port = sin_val;
    *fifo_port = 0;
    *fifo_port = cos_val;
}
