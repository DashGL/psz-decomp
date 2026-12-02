// FUN_02072c20 - readable. matched: src/arm9/FUN_02072c20.c
/* Queue or immediately begin a requested screen transition with optional fade-out. */
#include <psz_gameplay_v5.h>

s32 ScreenFlow_RequestState(ScreenFlowMgr *mgr, s32 target_state, s32 use_fade)
{
    if (!mgr->ready_flag && target_state != SCREEN_FLOW_STATE_NONE) {
        mgr->return_state = target_state;
        return 0;
    }
    if (!mgr->pending_hook && mgr->curr_state == 2 && target_state != SCREEN_FLOW_STATE_NONE &&
        ScreenFlow_RegisterHook(ScreenFlow_DeferredHook) == 1) {
        g_ScreenFlowPendingReq = target_state;
        g_ScreenFlowHookActive = 1;
        mgr->pending_hook = 1;
        return 1;
    }
    if (target_state == SCREEN_FLOW_STATE_NONE) {
        mgr->next_state = target_state;
        if (use_fade && !mgr->phase && !ScreenFade_IsActive()) {
            ScreenFade_Start(SCREEN_FADE_PARAM, SCREEN_FADE_PARAM, SCREEN_FADE_PARAM);
            mgr->phase = SCREEN_FLOW_PHASE_FADE;
        } else {
            ScreenFade_Cancel(SCREEN_FADE_PARAM);
            mgr->phase = SCREEN_FLOW_PHASE_EXIT;
        }
        return 1;
    }
    if (target_state < SCREEN_FLOW_STATE_NONE || target_state >= SCREEN_FLOW_MAX_STATES)
        return 0;
    if (mgr->phase)
        return 0;
    mgr->next_state = target_state;
    if (use_fade && mgr->phase != SCREEN_FLOW_PHASE_FADE) {
        ScreenFade_Start(SCREEN_FADE_PARAM, SCREEN_FADE_PARAM, SCREEN_FADE_PARAM);
        mgr->phase = SCREEN_FLOW_PHASE_FADE;
    } else
        mgr->phase = SCREEN_FLOW_PHASE_EXIT;
    return 1;
}
