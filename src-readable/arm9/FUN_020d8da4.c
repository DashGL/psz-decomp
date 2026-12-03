// FUN_020d8da4 - readable. matched: src/arm9/FUN_020d8da4.c
/* Compare two SBServer pointers by case-sensitive string value for the active sort key. */
#include "psz_upper_v8.h"
#pragma opt_propagation off

s32 Sb_CompareServersStringCase(SbServer **lhs_ptr, SbServer **rhs_ptr)
{
    SbServer *lhs = *lhs_ptr;
    SbServer *rhs = *rhs_ptr;
    SbServerList *slist = g_SbSortList;
    char *key_name = UPPER8_SB_SORT_KEY(slist);
    s32 order = Upper8_StrCmp(Sb_ServerGetStringValue(lhs, key_name, g_SbListEmptyStr), Sb_ServerGetStringValue(rhs, key_name, g_SbListEmptyStr));
    if (!order)
        return Sb_CompareServersDefault(lhs, rhs);
    if (!g_SbSortList->sort_ascending)
        order = -order;
    return order;
}
