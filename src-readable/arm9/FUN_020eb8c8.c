// FUN_020eb8c8 - readable. matched: src/arm9/FUN_020eb8c8.c
/* Static initializer: initialize the static fixed-point parameter pair (0, 4). */
#include "psz_upper_v4.h"

void StaticInit_FxParamPair(void)
{
    Upper4_StaticFxParam_Init(g_StaticFxParamPairLo, 0);
    Upper4_StaticFxParam_Init(g_StaticFxParamPairHi, 4);
}
