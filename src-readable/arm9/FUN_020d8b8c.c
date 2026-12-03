// FUN_020d8b8c - readable. matched: src/arm9/FUN_020d8b8c.c
/* Compare two SbServer records using the secondary (previous) sort key and direction. */
#include "psz_upper_v9.h"

#pragma opt_propagation off
s32 Sb_ComparePrevSort(SbServer *lhs, SbServer *rhs)
{
    SbServerList *slist = g_SbCurSortList;
    const char *sort_key = slist->prev_sort.key;
    s32 order;
    switch (slist->prev_sort.compare_mode) {
    case SB_SORT_INT:
        order = Sb_ServerGetIntValue(lhs, sort_key, 0) - Sb_ServerGetIntValue(rhs, sort_key, 0);
        break;
    case SB_SORT_FLOAT: {
        double diff = Sb_ServerGetFloatValue(lhs, sort_key, 0.0) - Sb_ServerGetFloatValue(rhs, sort_key, 0.0);
        if (!g_SbCurSortList->sort_ascending)
            diff = 0.0 - diff;
        if (UPPER9_TO_FLOAT(diff) > 0.0f)
            return 1;
        return -(UPPER9_TO_FLOAT(diff) < 0.0f);
    }
    case SB_SORT_STR_CASE:
        order = Upper9_StrCmp(Sb_ServerGetStringValue(lhs, sort_key, g_SbEmptyStr),
                              Sb_ServerGetStringValue(rhs, sort_key, g_SbEmptyStr));
        break;
    case SB_SORT_STR_NOCASE:
        order = Upper9_StrCaseCmp(Sb_ServerGetStringValue(lhs, sort_key, g_SbEmptyStr),
                                  Sb_ServerGetStringValue(rhs, sort_key, g_SbEmptyStr));
        break;
    default:
        return 0;
    }
    if (!g_SbCurSortList->sort_ascending)
        order = -order;
    return order;
}
