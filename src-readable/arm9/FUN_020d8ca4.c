// FUN_020d8ca4 - readable. matched: src/arm9/FUN_020d8ca4.c
/* Compare two SBServer pointers by the active integer sort key with tie-breaking. */
#include "psz_upper_v8.h"
#pragma opt_propagation off

s32 Sb_CompareServersInt(SbServer **lhs_ptr, SbServer **rhs_ptr)
{
    SbServer *lhs = *lhs_ptr;
    SbServer *rhs = *rhs_ptr;
    SbServerList *slist = g_SbSortList;
    char *key_name = UPPER8_SB_SORT_KEY(slist);
    s32 delta = Sb_ServerGetIntValue(lhs, key_name, 0) - Sb_ServerGetIntValue(rhs, key_name, 0);
    if (!delta)
        return Sb_CompareServersDefault(lhs, rhs);
    if (!g_SbSortList->sort_ascending)
        delta = -delta;
    return delta;
}
