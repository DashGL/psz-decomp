// FUN_02072b34 - readable. matched: src/arm9/FUN_02072b34.c
/* Tick the screen transition state machine across run, fade, exit, cleanup, and enter phases. */
#include <psz_gameplay_v5.h>

void ScreenFlow_Update(ScreenFlowMgr *mgr)
{
    ScreenFlow_TickTransition(mgr);
    switch (mgr->phase) {
    case SCREEN_FLOW_PHASE_RUN:
        ScreenFlow_OnUpdate(mgr, mgr->curr_state);
        break;
    case SCREEN_FLOW_PHASE_FADE:
        if (!ScreenFade_IsActive())
            mgr->phase = SCREEN_FLOW_PHASE_EXIT;
        else {
            ScreenFlow_OnUpdate(mgr, mgr->curr_state);
            break;
        }
    case SCREEN_FLOW_PHASE_EXIT:
        ScreenFlow_OnExit(mgr, mgr->curr_state);
        mgr->phase = SCREEN_FLOW_PHASE_CLEANUP;
    case SCREEN_FLOW_PHASE_CLEANUP:
        mgr->phase = SCREEN_FLOW_PHASE_ENTER;
    case SCREEN_FLOW_PHASE_ENTER:
        mgr->curr_state = mgr->next_state;
        mgr->next_state = SCREEN_FLOW_STATE_NONE;
        mgr->phase = SCREEN_FLOW_PHASE_RUN;
        ScreenFlow_OnEnter(mgr, mgr->curr_state);
        break;
    }
}
