// FUN_02072b08 - readable. matched: src/arm9/FUN_02072b08.c
/* Construct a NetFlowMgr with idle mode slots and reset the global flow lock variables. */
#include <psz_gameplay_v3.h>

NetFlowMgr *NetFlowMgr_Ctor(NetFlowMgr *mgr)
{
    mgr->state_a = 0;
    mgr->curr_mode = NET_FLOW_STATE_NONE;
    mgr->next_mode = NET_FLOW_STATE_NONE;
    mgr->prev_mode = NET_FLOW_STATE_NONE;
    mgr->auto_enabled = 1;
    mgr->busy_flag = 0;
    mgr->queued_mode = NET_FLOW_STATE_NONE;
    mgr->queued_arg = 0;
    mgr->aux_flag = 0;
    g_NetFlowPrevState = NET_FLOW_STATE_NONE;
    g_NetFlowGlobals.lock_state = 0;
    return mgr;
}
