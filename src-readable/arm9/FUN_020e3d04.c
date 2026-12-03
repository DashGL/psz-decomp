// FUN_020e3d04 - readable. matched: src/arm9/FUN_020e3d04.c
/* Advance ServerBrowser processing and stop QR2 search once browsing completes. */
#include "psz_upper_v6.h"

void DwcMatch_HandleSbUpdate(DwcSbInstance *sb_inst)
{
    if (sb_inst == 0)
        return;
    Upper6_Sb_Think(sb_inst);
    if (sb_inst->search_state)
        return;
    switch (Upper6_DwcMatch_GetCtrl()->match_type) {
    case DWC_MATCH_TYPE_ANYBODY:
    case DWC_MATCH_TYPE_FRIENDS_SEARCH:
        switch (Upper6_DwcMatch_GetCtrl()->match_state) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 11:
            Upper6_Sb_StopSearch(Upper6_DwcMatch_GetCtrl()->qr2_handle);
            break;
        }
        break;
    case DWC_MATCH_TYPE_FRIENDS_HOST:
        if (Upper6_DwcMatch_GetCtrl()->match_state == DWC_MATCH_STATE_CLIENT_WAIT)
            Upper6_Sb_StopSearch(Upper6_DwcMatch_GetCtrl()->qr2_handle);
        break;
    }
}
