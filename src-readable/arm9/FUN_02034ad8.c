// FUN_02034ad8 - readable. matched: src/arm9/FUN_02034ad8.c
/* Invoke virtual slot 5 (test_flag) on a scene collision object. */
#include <psz_stage_col.h>

u32 SceneCol_CheckFlagVcall(StageColBase *col_obj, u32 flag_mask)
{
    return col_obj->vtable->test_flag(col_obj, flag_mask);
}
