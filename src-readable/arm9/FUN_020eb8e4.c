// FUN_020eb8e4 - readable. matched: src/arm9/FUN_020eb8e4.c
/* Static initializer: initialize static bounds object from the default scalar parameter. */
#include "psz_upper_v4.h"

u32 StaticInit_BoundsFromStatic(void)
{
    return Upper4_StaticBounds_Init(g_StaticBoundsTarget, g_StaticFxParamPairLo, g_StaticFxParamPairLo);
}
