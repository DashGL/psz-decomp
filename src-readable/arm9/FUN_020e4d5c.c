// FUN_020e4d5c - readable. matched: src/arm9/FUN_020e4d5c.c
/* Notify matchmaking of a closed peer AID unless global close is already in progress. */
#include "psz_upper_v4.h"

void DwcMatch_NotifyCloseIfActive(s32 aid)
{
    if (Upper4_DwcMatch_GetCtrl()->close_state != DWC_MATCH_CLOSE_STATE_ACTIVE)
        Upper4_DwcMatch_NotifyClose(aid);
}
