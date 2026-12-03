// FUN_02016cc8 - readable. matched: src/arm9/FUN_02016cc8.c
/* Initialize a NitroSystem 2D font instance from an NFTR resource with the UTF-16 character reader. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dFontInitUTF16(NnsV2G2dFont *font, void *nftr_res)
{
    NNSi_G2dFontInitCommon(nftr_res, font);
    font->cb_read_char = g_NnsG2dUtf16ReadCharFn;
}
