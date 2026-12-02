// FUN_0209f5a0 - readable. matched: src/arm9/FUN_0209f5a0.c
/* Query a stage portal's hook state, active exit status, or exit-ID mismatch by selector mode. */
#include <psz_ui_v3.h>

s32 StagePortalObj_QueryState(StagePortalObj *portal, s32 query_mode)
{
    if (query_mode == STAGE_PORTAL_MODE_HOOK) {
        if (StageHookTable_Invoke(portal->portal_data->exit_id))
            return 1;
    } else if (query_mode == STAGE_PORTAL_MODE_ACTIVE) {
        s32 exit_id = portal->portal_data->exit_id;

        if (exit_id == portal->current_exit_id || AreaManager_QueryBlockExit(g_StagePortalDescTable, exit_id))
            return 1;
    } else if (query_mode == STAGE_PORTAL_MODE_MISMATCH) {
        if (portal->portal_data->exit_id != portal->current_exit_id)
            return 1;
    }
    return 0;
}
