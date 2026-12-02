// FUN_02034ae4 - readable. matched: src/arm9/FUN_02034ae4.c
/* Return 1 when virtual slot 5 (test_flag) on a scene collision object returns 0, else 0. */
#include <psz_stage_col.h>

int SceneCol_IsFlagClearVcall(StageColBase *col_obj, u32 flag_mask)
{
    return !col_obj->vtable->test_flag(col_obj, flag_mask);
}
