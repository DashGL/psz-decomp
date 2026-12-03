// FUN_02015538 - readable. matched: src/arm9/FUN_02015538.c
/* Look up the hardware text BG size code for pixel dimensions and program the text BG register. */
#include <psz_sdk_arm_v2.h>

void NNSi_G2dBGSetupText(s32 bg_id, s32 color_mode, s32 scr_width, s32 scr_height, s32 scr_base, s32 char_base)
{
    NnsV2G2dBGSizeEntry *size_entry = NNSi_G2dBGFindSizeEntry(g_NnsG2dBGSizeTableText, scr_width, scr_height);

    NNSi_G2dBGSetupTextEx(bg_id, size_entry->size_code, color_mode, scr_base, char_base);
}
