// FUN_0203496c - readable. matched: src/arm9/FUN_0203496c.c
/* Select child 0 or 1 from the collision pair using entry->child_selector, or return null if out of range. */
#include <psz_stage_col.h>

StageColChild *StageColPair_SelectChild(StageColPair *col_pair, const StageColSelectorEntry *entry)
{
    u32 selector = entry->child_selector;
    if (selector < STAGE_COL_PAIR_COUNT)
        return col_pair->children[selector];
    return 0;
}
