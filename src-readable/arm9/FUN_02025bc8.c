// FUN_02025bc8 - readable. matched: src/arm9/FUN_02025bc8.c
/* Start the SOCL library by storing its configuration, initializing CPS, and creating command pools. */
#include "psz_nns_arm_v3.h"

s32 SOCL_Startup(SoclConfig *config)
{
    SDK_RegisterVersionHook(NNS3_FN_PTR(SDK_VersionHookSentinel));
    if (g_SoclConfigD)
        return 0;
    g_SoclConfigD = config;
    SOCLi_InitCpsStack();
    return SOCLi_StartupCommandPackets();
}
