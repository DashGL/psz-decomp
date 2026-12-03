// FUN_020e15cc - readable. matched: src/arm9/FUN_020e15cc.c
/* Find the active GT2 connection handle matching the given peer AID. */
#include "psz_upper_v6.h"

u32 DwcConn_GetByAid(u32 target_aid)
{
    s32 slot_idx;
    u32 *slot_ptr;
    if (!g_DwcMainWork)
        return 0;
    for (slot_idx = 0, slot_ptr = g_DwcConnTable; slot_idx < DWC_CONN_MAX_SLOTS; slot_idx++, slot_ptr++) {
        if (*slot_ptr && target_aid == Upper6_Gt2_GetConnInfo(*slot_ptr)->aid)
            return g_DwcConnTable[slot_idx];
    }
    return 0;
}
