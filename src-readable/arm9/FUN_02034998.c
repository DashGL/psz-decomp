// FUN_02034998 - readable. matched: src/arm9/FUN_02034998.c
/* Invoke virtual dispatch slot 4 on a stage collision object. */
#include <psz_stage_col.h>

u32 StageColBase_DispatchSlot4(StageColBase *col_obj, u32 query_arg)
{
    return col_obj->vtable->slot4(col_obj, query_arg);
}
