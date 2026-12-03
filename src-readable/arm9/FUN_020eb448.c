// FUN_020eb448 - readable. matched: src/arm9/FUN_020eb448.c
/* Static initializer thunk initializing six fixed-point parameter globals. */
#include "psz_upper_v6.h"

void StaticInit_FxParamTableB(void)
{
    Upper6_StaticFxParam_Init(g_StaticFxParamB5, STATIC_FX_PARAM_28672);
    Upper6_StaticFxParam_Init(g_StaticFxParamB4, STATIC_FX_PARAM_122880);
    Upper6_StaticFxParam_Init(g_StaticFxParamB3, STATIC_FX_PARAM_28672);
    Upper6_StaticFxParam_Init(g_StaticFxParamB2, STATIC_FX_PARAM_69632);
    Upper6_StaticFxParam_Init(g_StaticFxParamB1, STATIC_FX_PARAM_2048);
    Upper6_StaticFxParam_Init(g_StaticFxParamB0, STATIC_FX_PARAM_102400);
}
