// FUN_0205cf38 - readable. matched: src/arm9/FUN_0205cf38.c
/* Decode a master brightness MMIO register into a signed factor in [-16, +16]. */
#include <psz_nns_g3d.h>

s32 GXi_GetMasterBright(const vu16 *bright_reg)
{
    u16 bright_mode = *bright_reg & GX_MASTER_BRIGHT_MODE_MASK;

    if (bright_mode == 0)
        return 0;
    if (bright_mode == GX_MASTER_BRIGHT_MODE_UP)
        return *bright_reg & GX_MASTER_BRIGHT_FACTOR_MASK;
    if (bright_mode == GX_MASTER_BRIGHT_MODE_DOWN)
        return -(*bright_reg & GX_MASTER_BRIGHT_FACTOR_MASK);
    return 0;
}
