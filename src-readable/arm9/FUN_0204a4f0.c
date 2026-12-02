// FUN_0204a4f0 - readable. matched: src/arm9/FUN_0204a4f0.c
/* Load middle and field effect banks for the active stage area and acquire weapon archive. */
#include <psz_stage_v3.h>

void AuraFxMgr_LoadStageBanks(void)
{
    StageAreaKeyBufV3 area_key;
    AreaMgr_GetAreaKeyV3(&area_key, g_CombatAreaMgrV3);
    EffectBank_LoadMiddleV3();
    if (!AreaKey_GetCityVariantV3(&area_key, 0))
        EffectBank_LoadFieldV3();
    WeaponArchive_Acquire();
}
