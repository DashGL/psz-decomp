// FUN_0204f358 - readable. matched: src/arm9/FUN_0204f358.c
/* Unload stage-scoped spawn, save, actor-FX, minimap, equip, zone, and aura subsystems. */
#include <psz_stage_v3.h>

void MagMgr_UnloadStage(void)
{
    SpawnTimerMgr_StopAllV3(SpawnTimerMgr_GetInstanceV3());
    SaveBufMgr_GetObjectV3();
    SaveBufMgr_ShutdownV3();
    ActorFxTable_ForwardDestroyV3();
    MinimapGrid_CleanupV3();
    ItemParamDB_ReleasePlayerEqV3();
    ZoneMgr_UnloadActiveSlotV3();
    ZoneMgr_UnloadV3(MagStage_GetInfoV3());
    AuraFxMgr_InitV3(AuraFxMgr_GetInstanceV3());
}
