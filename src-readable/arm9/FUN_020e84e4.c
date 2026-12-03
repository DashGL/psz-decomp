// FUN_020e84e4 - readable. matched: src/arm9/FUN_020e84e4.c
/* Look up the assigned peer AID for a profile ID in the match peer table. */
#include "psz_upper_v6.h"

s32 DwcMatch_FindAidByProfileId(s32 profile_id, s32 include_host)
{
    s32 slot_idx = UPPER6_SELECT(include_host == 0, 1, 0);
    for (; slot_idx <= Upper6_DwcMatch_GetCtrl()->num_clients; slot_idx++) {
        if (profile_id == Upper6_DwcMatch_GetCtrl()->peer_pids[slot_idx])
            return Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx];
    }
    return DWC_MATCH_AID_INVALID;
}
