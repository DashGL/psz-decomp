// FUN_020155b8 - readable. matched: src/arm9/FUN_020155b8.c
/* Look up the hardware affine-extended BG size code and program the extended BG register. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupAffineExt(s32 bg_id, s32 scr_width, s32 scr_height, s32 scr_base, s32 char_base)
{
    NnsV2G2dBGSizeEntry *size_entry = NNSi_G2dBGFindSizeEntry(g_NnsG2dBGSizeTableExt, scr_width, scr_height);

    NNSi_G2dBGSetupAffineExtEx(bg_id, size_entry->size_code, g_NnsG2dBGAffineAreaOver, scr_base, char_base);
}
