// FUN_020e26a8 - readable. matched: src/arm9/FUN_020e26a8.c
/* Base64-encode an input byte buffer into an output buffer. */
#include "psz_upper_v1.h"

s32 DwcBase64_Encode(const void *input, u32 length, void *output, u32 capacity)
{
    return DwcBase64_EncodeInternal(input, length, output, capacity);
}
