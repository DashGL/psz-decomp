// FUN_0204a4cc - readable. matched: src/arm9/FUN_0204a4cc.c
/* Destroy the global aura effect manager singleton and unload the global effect bank. */
#include <psz_stage_v3.h>

void AuraFxMgr_Shutdown(void)
{
    AuraFxMgrV3 *mgr = g_AuraFxMgrV3;
    STAGE_V3_SAFE_DELETE_VT1(mgr, g_AuraFxMgrV3);
    EffectBank_UnloadGlobalV3();
}
