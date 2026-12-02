// FUN_020304e8 - readable. matched: src/arm9/FUN_020304e8.c
/* Release the stage object's optional handle child when attached. */
#include <psz_stage_col.h>

void StageObjBase_ReleaseChildHandle(StageObjBase *stage_obj)
{
    void *child = stage_obj->handle_child;
    if (child)
        StageHandle_Release(child);
}
