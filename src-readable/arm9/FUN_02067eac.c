// FUN_02067eac - readable. matched: src/arm9/FUN_02067eac.c
/* Read the low 16-bit hardware counter directly from Timer 0 (REG_TM0CNT_L). */
#include <psz_nitro_arm_v2.h>

s32 OS_GetTickLo(void)
{
    return HW_REG_TM0CNT_L;
}
