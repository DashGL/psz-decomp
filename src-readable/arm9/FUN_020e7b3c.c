// FUN_020e7b3c - readable. matched: src/arm9/FUN_020e7b3c.c
/* Close all GT2 connections and finish abort if matchmaking is not already closing. */
#include "psz_upper_v4.h"

void DwcMatch_AbortIfNotClosing(void)
{
    if (Upper4_DwcMatch_GetCtrl()->match_state != DWC_MATCH_STATE_CLOSING
        && Upper4_DwcMatch_GetCtrl()->match_state != DWC_MATCH_STATE_ABORTING) {
        DwcMatch_CloseAllConnections();
        Upper4_DwcMatch_FinishAbort(1);
    }
}
