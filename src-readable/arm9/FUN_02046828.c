// FUN_02046828 - readable. matched: src/arm9/FUN_02046828.c
/* Identity mapping callback returning the input animation value unchanged. */
#include <psz_stage_ext.h>

s32 FxAnim_IdentityValue(s32 raw_val)
{
    return raw_val;
}
