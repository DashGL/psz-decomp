// FUN_020304b8 - readable. matched: src/arm9/FUN_020304b8.c
/* Forward collider descriptor data to the stage object's move child with force flag set. */
#include <psz_stage_ext.h>

void StageObj_ForwardChildDesc(StageObjExt *stage_obj, void *desc_data)
{
    void *move_node = stage_obj->move_child;
    if (move_node)
        StageExt_ColShapeSetDesc(move_node, desc_data, 1);
}
