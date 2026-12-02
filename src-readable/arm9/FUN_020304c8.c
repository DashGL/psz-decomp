// FUN_020304c8 - readable. matched: src/arm9/FUN_020304c8.c
/* Forward a movement delta vector and heading to the stage object's move child if present. */
#include <psz_stage_col.h>

void StageObjBase_MoveChild(StageObjBase *stage_obj, void *delta_vec, u32 heading)
{
    void *child = stage_obj->move_child;
    if (child)
        StageMove_ApplyHeading(child, delta_vec, heading);
}
