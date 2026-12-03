// FUN_020e83a8 - readable. matched: src/arm9/FUN_020e83a8.c
/* Find the lowest unused AID in 0..31 not assigned to any current match peer. */
#include "psz_upper_v6.h"

s32 DwcMatch_AllocLowestFreeAid(void)
{
    u8 candidate_aid = 0;
    s32 slot_idx;
    for (; candidate_aid < DWC_MATCH_AID_MAX; candidate_aid++) {
        for (slot_idx = 0; slot_idx <= Upper6_DwcMatch_GetCtrl()->max_clients; slot_idx++) {
            if (candidate_aid == Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx])
                break;
        }
        if (slot_idx > Upper6_DwcMatch_GetCtrl()->max_clients)
            break;
    }
    return candidate_aid;
}
