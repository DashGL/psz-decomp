// FUN_02012b2c - readable. matched: src/arm9/FUN_02012b2c.c
/* Relocate the raw palette data offset inside an unpacked G2D palette data header. */
#include <psz_sdk_arm.h>

void NNS_G2dUnpackPaletteData(NnsG2dPaletteData *pltt_data)
{
    SDK_ARM_FIXUP_REL_PTR(pltt_data->raw_data_ptr, pltt_data);
}
