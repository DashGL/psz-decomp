// FUN_020c1334 - readable. matched: src/arm9/FUN_020c1334.c
/* Return the unsigned 32-bit absolute magnitude of a signed 32-bit integer (modulo 2^32). */
#include <psz_engine_ext.h>

u32 Math_AbsU32(s32 signed_val)
{
    if (signed_val < 0)
        return EXT_ABS_NEG_U32(signed_val);
    return EXT_TO_U32(signed_val);
}
