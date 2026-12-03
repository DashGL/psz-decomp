// FUN_020e4d78 - readable. matched: src/arm9/FUN_020e4d78.c
/* Remove a peer slot from the match table by profile ID. */
#include "psz_upper_v6.h"

s32 DwcMatch_RemoveByProfileId(u32 profile_id, s32 peer_count)
{
    s32 slot_idx;
    if (!Upper6_DwcMatch_GetCtrl())
        return 0;
    for (slot_idx = 0; slot_idx < peer_count; slot_idx++) {
        if (UPPER6_TO_U32(Upper6_DwcMatch_GetCtrl()->peer_pids[slot_idx]) == profile_id) {
            Upper6_DwcMatch_RemoveSlot(slot_idx, peer_count);
            return 1;
        }
    }
    return 0;
}
