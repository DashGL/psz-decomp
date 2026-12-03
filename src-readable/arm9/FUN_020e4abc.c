// FUN_020e4abc - readable. matched: src/arm9/FUN_020e4abc.c
/* Clear matchmaking search flags and stop the active ServerBrowsing search. */
#include "psz_upper_v4.h"

void DwcMatch_ClearSearchAndStop(void)
{
    if (Upper4_DwcMatch_GetCtrl()->match_state != DWC_MATCH_STATE_CLOSING) {
        Upper4_DwcMatch_GetCtrl()->search_flag = 0;
        Upper4_DwcMatch_GetCtrl()->cancel_flag = 0;
        Upper4_Sb_StopSearch(Upper4_DwcMatch_GetCtrl()->sb_handle);
    }
}
