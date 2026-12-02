// FUN_02072d60 - readable. matched: src/arm9/FUN_02072d60.c
/* Dispatch any queued network flow transition, or start the default flow when completely idle. */
#include <psz_gameplay_v3.h>

void NetFlowMgr_Update(NetFlowMgr *mgr)
{
    if (mgr->queued_mode != NET_FLOW_STATE_NONE &&
        Gp3_NetFlowRequest(mgr, mgr->queued_mode, mgr->queued_arg) == 1) {
        mgr->queued_mode = NET_FLOW_STATE_NONE;
        mgr->queued_arg = 0;
    }
    if (!mgr->busy_flag && mgr->auto_enabled &&
        mgr->next_mode == NET_FLOW_STATE_NONE && mgr->curr_mode == NET_FLOW_STATE_NONE)
        Gp3_NetFlowRequest(mgr, NET_FLOW_DEFAULT_TARGET, NET_FLOW_DEFAULT_ARG);
}
