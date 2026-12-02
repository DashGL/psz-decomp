// FUN_0204285c - readable. matched: src/arm9/FUN_0204285c.c
/* Reset stage sub-managers, zero the tick counter, and clear all event slots. */
#include <psz_model3d.h>

void StageEventMgr_Reset(StageEventMgr *mgr)
{
    StageSubMgr_Reset(g_StageSubMgr);
    EnemyPoolMgr_Reset(g_EnemyPoolMgr);
    mgr->tick = 0;
    StageEventMgr_ClearSlots(mgr);
}
