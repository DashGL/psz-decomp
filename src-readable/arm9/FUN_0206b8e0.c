// FUN_0206b8e0 - readable. matched: src/arm9/FUN_0206b8e0.c
/* Write the PMIC op-amp control register when LCD power is currently enabled. */
#include <psz_nitro_arm_v2.h>

u32 PMi_SetOpAmpControl(u32 value)
{
    if (!PM_GetLCDPower())
        return PM_RESULT_SUCCESS;

    return PMi_WriteRegister(PM_PMIC_REG_OP_AMP, value & 0xffffu);
}
