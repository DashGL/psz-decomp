// FUN_02012b1c - readable. matched: src/arm9/FUN_02012b1c.c
/* Relocate the palette index table offset inside an unpacked G2D palette compression info block. */
#include <psz_sdk_arm.h>

void NNS_G2dUnpackPaletteCompInfo(NnsG2dPaletteCompressInfo *comp_info)
{
    SDK_ARM_FIXUP_REL_PTR(comp_info->pltt_idx_tbl_ptr, comp_info);
}
