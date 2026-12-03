// FUN_020576b8 - readable. matched: src/arm9/FUN_020576b8.c
/* Zero-initialize a 36-byte MATH/CTRDG context structure via MI_CpuFill8. */
#include "psz_nitro_arm_v3.h"

void MATH_ClearContext36(void *ctx)
{
    MI_CpuFill8(ctx, 0, MATH_WORK_CLEAR_SIZE);
}
