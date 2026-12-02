// FUN_02072d28 - readable. matched: src/arm9/FUN_02072d28.c
/* Record the fallback return screen when aborting an active screen and request exit (-1). */
#include <psz_gameplay_v5.h>

void ScreenFlow_AbortToFallback(VolatileScreenFlowMgr *mgr)
{
    s32 active_state = mgr->curr_state;

    if (active_state != SCREEN_FLOW_STATE_NONE) {
        if (active_state == 0 || active_state == 10 || active_state == 2)
            mgr->return_state = mgr->curr_state;
        else
            mgr->return_state = 0;
        ScreenFlow_RequestState(GP5_AS_SCREEN_FLOW(mgr), SCREEN_FLOW_STATE_NONE, 0);
        mgr->pending_hook = 0;
        mgr->ready_flag = 0;
    }
}
