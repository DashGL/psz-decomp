// FUN_0204f3d4 - readable. matched: src/arm9/FUN_0204f3d4.c
/* Tick stage zone, aura FX, minimap, actor FX, spawn timers, and session counters. */
#include <psz_stage_v3.h>

void MagMgr_UpdateStage(void)
{
    ZoneMgr_UpdateV3(MagStage_GetInfoV3());
    ZoneMgr_TickActiveSlotV3();
    AuraFxMgr_TickV3(AuraFxMgr_GetInstanceV3());
    MinimapGrid_UpdateV3();
    ActorFxTable_UpdateAllV3();
    SpawnTimerMgr_UpdateAllV3(SpawnTimerMgr_GetInstanceV3());
    PlaySession_TickCounterV3();
}
