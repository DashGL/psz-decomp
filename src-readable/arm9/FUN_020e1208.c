// FUN_020e1208 - readable. matched: src/arm9/FUN_020e1208.c
/* Start friend-hosted matchmaking if online and ready. */
#include "psz_upper_v6.h"

s32 DwcMain_StartMatchFriends(s32 max_players, s32 match_cb, s32 match_param, s32 new_client_cb, s32 new_client_param)
{
    if (Upper6_DwcError_HasError() || g_DwcMainWork->state != DWC_STATE_READY)
        return 0;
    Upper6_DwcConn_ClearTables();
    g_DwcMainWork->match_friends_cb = match_cb;
    g_DwcMainWork->match_friends_param = match_param;
    g_DwcMainWork->own_aid = 0;
    Upper6_DwcMain_SetState(DWC_STATE_MATCHING);
    DwcMatch_StartFriendsHost(UPPER6_TO_U8(max_players - 1), UPPER6_TO_S32(Upper6_DwcMain_MatchDoneCb), 0, new_client_cb, new_client_param);
    return 1;
}
