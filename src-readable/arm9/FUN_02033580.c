// FUN_02033580 - readable. matched: src/arm9/FUN_02033580.c
/* Resolve a stage dispatch object by ID and invoke its virtual slot 2 trigger if found. */
#include <psz_stage_col.h>

void StageDispatch_InvokeById(u32 dispatch_id)
{
    StageDispatchObj *dispatch_obj = StageDispatch_FindById(dispatch_id);
    if (dispatch_obj)
        dispatch_obj->vtable->on_trigger(dispatch_obj);
}
