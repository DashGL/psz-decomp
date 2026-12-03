// FUN_020eb90c - readable. matched: src/arm9/FUN_020eb90c.c
/* Static initializer: initialize four static fixed-point parameters. */
#include "psz_upper_v4.h"

void StaticInit_FxParamQuad(void)
{
    Upper4_StaticFxParam_Init(g_StaticFxParamQuad0, STATIC_FX_VAL_12288);
    Upper4_StaticFxParam_Init(g_StaticFxParamQuad1, STATIC_FX_VAL_16384);
    Upper4_StaticFxParam_Init(g_StaticFxParamQuad2, STATIC_FX_VAL_122880);
    Upper4_StaticFxParam_Init(g_StaticFxParamQuad3, STATIC_FX_VAL_131072);
}
