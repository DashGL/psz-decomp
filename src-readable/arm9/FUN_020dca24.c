// FUN_020dca24 - readable. matched: src/arm9/FUN_020dca24.c
/* Decode a packed DWC BM Wi-Fi channel value based on bit 1 encoding. */
#include "psz_upper_v3.h"

u32 DwcBm_DecodeChannelValue(s32 packed_val)
{
    if (packed_val & 2)
        return UPPER_EXTRACT_CH_BYTE(packed_val);
    return UPPER_SHIFT_MASK_U8(packed_val);
}
