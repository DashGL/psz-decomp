// FUN_0204a498 - readable. matched: src/arm9/FUN_0204a498.c
/* Create the global aura effect manager singleton and load global effect databases. */
#include <psz_stage_v3.h>

void AuraFxMgr_Startup(void)
{
    if (!g_AuraFxMgrV3) {
        AuraFxMgrV3 *mgr = psz_new(AURA_FX_MGR_SIZE);
        if (mgr)
            mgr = AuraFxMgr_CtorV3(mgr);
        g_AuraFxMgrV3 = mgr;
    }
    WeaponIdDB_LoadV3();
    EffectIdDB_LoadV3();
    MagParamDB_LoadV3();
    EffectBank_LoadGlobalV3();
}
