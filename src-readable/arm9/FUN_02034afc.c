// FUN_02034afc - readable. matched: src/arm9/FUN_02034afc.c
/* Test whether the stage object's move-child flag halfword has any bits in mask set. */
#include <psz_stage_v2.h>

s32 StageObj_HasChildFlag(StageObjV2 *stage_obj, u32 flag_mask)
{
    StageMoveChildFlags *move_node = stage_obj->move_child;
    if (move_node) {
        if (move_node->flags & flag_mask)
            return 1;
        return 0;
    }
    return 0;
}
