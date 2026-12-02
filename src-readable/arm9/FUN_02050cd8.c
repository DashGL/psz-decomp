// FUN_02050cd8 - readable. matched: src/arm9/FUN_02050cd8.c
/* Release every active 12-byte resource triple entry in a combat resource list. */
#include <psz_gameplay_v4.h>

CombatResTripleList *CombatResTripleList_ReleaseAll(CombatResTripleList *res_list)
{
    s32 total = res_list->count;
    s32 idx;

    for (idx = 0; idx < total; idx++)
        Gp4_ReleaseResTriple(&res_list->entries[idx]);
    return res_list;
}
