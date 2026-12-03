// FUN_02015578 - readable. matched: src/arm9/FUN_02015578.c
/* Look up the hardware affine BG size code for pixel dimensions and program the affine BG register. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupAffine(s32 bg_id, s32 scr_width, s32 scr_height, s32 scr_base, s32 char_base)
{
    NnsV2G2dBGSizeEntry *size_entry = NNSi_G2dBGFindSizeEntry(g_NnsG2dBGSizeTableAffine, scr_width, scr_height);

    NNSi_G2dBGSetupAffineEx(bg_id, size_entry->size_code, g_NnsG2dBGAffineAreaOver, scr_base, char_base);
}
