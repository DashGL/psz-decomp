// FUN_020e4f6c - readable. matched: src/arm9/FUN_020e4f6c.c
/* Recompute the active client count from the matchmaking AID bitmap. */
#include "psz_upper_v6.h"

void DwcMatch_RecomputeClientCount(void)
{
    s32 active_clients = -1;
    s32 bit_idx;
    for (bit_idx = 0; bit_idx < DWC_CONN_MAX_SLOTS; bit_idx++) {
        if (Upper6_DwcMatch_GetCtrl()->aid_bitmap & (1u << bit_idx))
            active_clients++;
    }
    if (active_clients == -1)
        Upper6_DwcMatch_GetCtrl()->active_client_count = 0;
    else
        Upper6_DwcMatch_GetCtrl()->active_client_count = active_clients;
}
