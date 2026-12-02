// FUN_020b2ed4 - readable. matched: src/arm9/FUN_020b2ed4.c
/* Query whether all enemies in the current stage block have been cleared. */
#include <psz_ui_v3.h>

u32 StageEventHook_IsBlockCleared(void)
{
    StageBlockDescTable *desc_tbl = g_StagePortalDescTable;

    return EnemyPool_IsBlockCleared(g_TechStageSlotMgr, desc_tbl->current_block_id, 0);
}
