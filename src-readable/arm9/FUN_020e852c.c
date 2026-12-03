// FUN_020e852c - readable. matched: src/arm9/FUN_020e852c.c
/* Build the client AID bitmap excluding host bit 0, either from bitmap or peer list. */
#include "psz_upper_v6.h"

u32 DwcMatch_GetClientAidBitmap(s32 use_cached_bitmap)
{
    u32 aid_mask = 0;
    s32 slot_idx;
    if (use_cached_bitmap)
        return Upper6_DwcMatch_GetCtrl()->aid_bitmap & ~1u;
    for (slot_idx = 1; slot_idx <= Upper6_DwcMatch_GetCtrl()->num_clients; slot_idx++)
        aid_mask |= 1 << Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx];
    return aid_mask;
}
