// FUN_02034b14 - readable. matched: src/arm9/FUN_02034b14.c
/* Return 1 when SceneCol_TestFlag reports the requested collision mask is clear, else 0. */
#include <psz_stage_col.h>

u32 SceneCol_IsFlagClear(void *col_obj, u32 flag_mask)
{
    int flag_set = SceneCol_TestFlag(col_obj, flag_mask);
    if (flag_set == 0)
        return 1;
    return 0;
}
