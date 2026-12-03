// FUN_020e7a8c - readable. matched: src/arm9/FUN_020e7a8c.c
/* Complete matchmaking on success or handle cancel/retry according to match type. */
#include "psz_upper_v6.h"

void DwcMatch_FinishWithResult(s32 cancel_mode)
{
    if (cancel_mode == 0) {
        DwcMatch_CompleteMatch();
        return;
    }
    Upper6_DwcMatch_ResetPeerList(cancel_mode);
    if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_HOST
        || Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_CLIENT) {
        s32 is_self = UPPER6_BOOL_SELECT(Upper6_DwcMatch_GetCtrl()->new_client_pid == 0);
        Upper6_DwcMatch_GetCtrl()->match_cb(
            0,
            1,
            is_self,
            0,
            DwcFriend_FindByProfileId(Upper6_DwcMatch_GetCtrl()->new_client_pid),
            Upper6_DwcMatch_GetCtrl()->match_cb_param);
    } else if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_ANYBODY) {
        if (cancel_mode == 1) {
            if (DwcMatch_HandleSbError(Upper6_DwcMatch_StartSbSearch(0)) == 0)
                return;
        }
    } else if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_SEARCH) {
        if (cancel_mode == 1)
            Upper6_DwcMatch_SendHostSync(0, 0, 0);
    }
}
