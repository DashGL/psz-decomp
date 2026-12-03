// FUN_020d86e4 - readable. matched: src/arm9/FUN_020d86e4.c
/* Return non-zero if a string pointer equals the shared ServerBrowsing null-key sentinel. */
#include "psz_upper_v3.h"

s32 SbServer_IsNullKeyString(u32 str_ptr)
{
    return str_ptr == g_SbKeyTableWords[1];
}
