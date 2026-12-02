// FUN_020304d8 - readable. matched: src/arm9/FUN_020304d8.c
/* Disable the stage object's move child collider if attached, preserving caller r1. */
#include <psz_stage_ext.h>

void StageObj_DisableMoveChild(StageObjExt *stage_obj)
{
    void *move_node = stage_obj->move_child;
    if (move_node)
        StageExt_ColShapeDisable(move_node);
}
