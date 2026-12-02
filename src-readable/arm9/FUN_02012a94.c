// FUN_02012a94 - readable. matched: src/arm9/FUN_02012a94.c
/* Relocate the raw pixel data offset inside an unpacked G2D BG character data header. */
#include <psz_sdk_arm.h>

void NNS_G2dUnpackBGCharacterData(NnsG2dCharData *char_data)
{
    SDK_ARM_FIXUP_REL_PTR(char_data->raw_data_ptr, char_data);
}
