// FUN_020e11a4 - readable. matched: src/arm9/FUN_020e11a4.c
/* Start random (anybody) matchmaking if online and ready. */
#include "psz_upper_v6.h"

s32 DwcMain_StartMatchAnybody(s32 max_players, s32 filter_str, s32 match_cb, s32 match_param, s32 eval_cb, s32 eval_param)
{
    if (Upper6_DwcError_HasError() || g_DwcMainWork->state != DWC_STATE_READY)
        return 0;
    Upper6_DwcConn_ClearTables();
    g_DwcMainWork->match_anybody_cb = match_cb;
    g_DwcMainWork->match_anybody_param = match_param;
    Upper6_DwcMain_SetState(DWC_STATE_MATCHING);
    Upper6_DwcMatch_StartAnybody(UPPER6_TO_U8(max_players - 1), filter_str, UPPER6_MATCH_CB_PTR(Upper6_DwcMain_MatchDoneCb), 0, eval_cb, eval_param);
    return 1;
}
