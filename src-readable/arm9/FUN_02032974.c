// FUN_02032974 - readable. matched: src/arm9/FUN_02032974.c
/* Enter the current block: update QuestManager block ID, trigger matching script, sync. */
#include <psz_scene.h>

extern void *g_ScriptMgr;

void AreaManager_EnterBlock(AreaManagerState *mgr)
{
    QuestEventRecord ev_rec;
    int block_idx = mgr->curr_block_idx;

    QuestManager_GetInstance()->current_block_id = block_idx;
    mgr->area_flags = AREA_FLAG_ACTIVE;
    mgr->state_timer = 0;
    if (mgr->map_data)
        AreaMapData_EnterBlock(mgr->map_data, block_idx);
    QuestEventRecord_Init(&ev_rec);
    if (QuestEvent_FindActive(&ev_rec) &&
        AreaCoord_Equals(AreaMgr_CurrCoordPtr(mgr), &ev_rec.coord)) {
        QuestScriptHeader *script = QuestEvent_GetScript(&ev_rec);
        if (script) {
            void *script_mgr = g_ScriptMgr;
            if (script_mgr)
                ScriptMgr_StartEvent(script_mgr, script, script->script_id);
        }
    }
    AreaManager_SyncBlockState(mgr, AreaMgr_CurrCoordPtr(mgr));
    AreaManager_Update(mgr);
}
