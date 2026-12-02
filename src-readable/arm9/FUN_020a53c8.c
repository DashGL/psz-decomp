// FUN_020a53c8 - readable. matched: src/arm9/FUN_020a53c8.c
/* Queue a pending menu request if a touch menu controller is active and clear its results. */
#include <psz_hud_sys.h>

int TouchMenuMgr_QueueRequest(u32 request_id)
{
    if (g_MenuMgrState.controller) {
        g_MenuMgrState.request_pending = 1;
        g_MenuMgrState.pending_request = request_id;
        g_MenuMgrState.controller->result_flag = 0;
        g_MenuMgrState.controller->sub_result = 0;
        return 1;
    }
    return 0;
}
