// FUN_02001440 - readable. matched: src/arm9/FUN_02001440.c
/* Encode a single wide character via the active locale character encoder (wctomb). */
#include <psz_sdk_arm_v3.h>

s32 MSL_WideCharToMultiByte(u8 *dst, u16 wc)
{
    return g_MslLocaleState.char_ops->encode_mb(dst, wc);
}
