// FUN_020d8dfc - readable. matched: src/arm9/FUN_020d8dfc.c
/* Compare two SBServer pointers by case-insensitive string value for the active sort key. */
#include "psz_upper_v8.h"
#pragma opt_propagation off

s32 Sb_CompareServersStringNoCase(SbServer **lhs_ptr, SbServer **rhs_ptr)
{
    SbServer *lhs = *lhs_ptr;
    SbServer *rhs = *rhs_ptr;
    SbServerList *slist = g_SbSortList;
    char *key_name = UPPER8_SB_SORT_KEY(slist);
    s32 order = Upper8_StrCaseCmp(Sb_ServerGetStringValue(lhs, key_name, g_SbListEmptyStr), Sb_ServerGetStringValue(rhs, key_name, g_SbListEmptyStr));
    if (!order)
        return Sb_CompareServersDefault(lhs, rhs);
    if (!g_SbSortList->sort_ascending)
        order = -order;
    return order;
}
