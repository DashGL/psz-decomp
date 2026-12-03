// FUN_020eb314 - readable. matched: src/arm9/FUN_020eb314.c
/* Static initializer thunk initializing eight fixed-point parameter globals. */
#include "psz_upper_v6.h"

void StaticInit_FxParamTableA(void)
{
    Upper6_StaticFxParam_Init(g_StaticFxParamA0, STATIC_FX_PARAM_8192);
    Upper6_StaticFxParam_Init(g_StaticFxParamA3, STATIC_FX_PARAM_9011);
    Upper6_StaticFxParam_Init(g_StaticFxParamA2, STATIC_FX_PARAM_4096);
    Upper6_StaticFxParam_Init(g_StaticFxParamA1, STATIC_FX_PARAM_4915);
    Upper6_StaticFxParam_Init(g_StaticFxParamA4, STATIC_FX_PARAM_6144);
    Upper6_StaticFxParam_Init(g_StaticFxParamA5, STATIC_FX_PARAM_8192);
    Upper6_StaticFxParam_Init(g_StaticFxParamA6, STATIC_FX_PARAM_10240);
    Upper6_StaticFxParam_Init(g_StaticFxParamA7, STATIC_FX_PARAM_12288);
}
