// FUN_0206b90c - readable. matched: src/arm9/FUN_0206b90c.c
/* Read the PMIC control register and report current top and bottom LCD backlight states. */
#include <psz_nitro_arm_v2.h>

s32 PM_GetBackLight(s32 *top_out, s32 *bottom_out)
{
    u16 ctrl_reg;
    s32 status = PMi_ReadRegister(PM_PMIC_REG_CONTROL, &ctrl_reg);

    if (status)
        return status;

    if (top_out)
        *top_out = NITRO_SEL_BIT(ctrl_reg, PM_PMIC_CTRL_BACKLIGHT_TOP);
    if (bottom_out)
        *bottom_out = NITRO_SEL_BIT(ctrl_reg, PM_PMIC_CTRL_BACKLIGHT_BOTTOM);

    return status;
}
