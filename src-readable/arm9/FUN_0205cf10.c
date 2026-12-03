// FUN_0205cf10 - readable. matched: src/arm9/FUN_0205cf10.c
/* Encode a signed master brightness level (-16..+16) into a MASTER_BRIGHT hardware register. */
#include "psz_nitro_arm_v4.h"

void GXx_SetMasterBrightness_(u16 *reg, s32 brightness)
{
    if (!brightness)
        *reg = 0;
    else if (brightness > 0)
        *reg = brightness | GX_MASTER_BRIGHT_UP_BIT;
    else
        *reg = (-brightness) | GX_MASTER_BRIGHT_DOWN_BIT;
}
