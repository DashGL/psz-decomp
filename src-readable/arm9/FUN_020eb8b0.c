// FUN_020eb8b0 - readable. matched: src/arm9/FUN_020eb8b0.c
/* Static initializer: initialize static 3D vector from the default scalar parameter. */
#include "psz_upper_v4.h"

u32 StaticInit_Vec3FromStatic(void)
{
    return Upper4_Vec3_CopyFromPtrs(g_StaticVec3CopyTarget, g_StaticFxParamPairLo,
                                     g_StaticFxParamPairLo, g_StaticFxParamPairLo);
}
