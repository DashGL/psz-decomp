// FUN_020d8e54 - readable. matched: src/arm9/FUN_020d8e54.c
/* Sort the server list by sort_info and direction, preserving the prior key as a tie-breaker. */
#include "psz_upper_v9.h"

void Sb_ServerListSort(SbServerList *slist, s32 ascending, SbSortInfo sort_info)
{
    SbSortCmpFn cmp_fn;
    switch (sort_info.compare_mode) {
    case SB_SORT_INT:
        cmp_fn = Sb_CompareInt;
        break;
    case SB_SORT_FLOAT:
        cmp_fn = Sb_CompareFloat;
        break;
    case SB_SORT_STR_CASE:
        cmp_fn = Sb_CompareStrCase;
        break;
    case SB_SORT_STR_NOCASE:
        cmp_fn = Sb_CompareStrNoCase;
        break;
    default:
        cmp_fn = Sb_CompareStrNoCase;
        break;
    }
    if (!Upper9_StrLen(slist->prev_sort.key))
        slist->prev_sort = sort_info;
    else if (Upper9_StrCmp(sort_info.key, slist->cur_sort.key))
        slist->prev_sort = slist->cur_sort;
    slist->cur_sort = sort_info;
    slist->sort_ascending = ascending;
    g_SbCurSortList = slist;
    Gs_ArraySort(slist->servers, cmp_fn);
}
