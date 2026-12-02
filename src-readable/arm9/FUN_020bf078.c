// FUN_020bf078 - readable. matched: src/arm9/FUN_020bf078.c
/* Tear down and release a collision slot's bound shape object, then unlink and reset the slot. */
#include <psz_engine_v5.h>
#pragma opt_common_subs off

#ifdef __cplusplus
extern "C" {
#endif

void Col2D_ClearSlot(Col2dSlot *slot)
{
    s32 is_empty = ENG5_IS_NULL_PTR(slot->payload);

    if (!is_empty) {
        if (slot->payload) {
            Col2D_ShapeObjTeardown(slot->payload);
            Col2D_ReleaseShapeObj(Col2D_GetPool(), slot->payload);
            slot->payload = 0;
        }
        Col2D_UnlinkSlot(slot);
        Col2D_ResetSlotFields(slot);
    }
}

#ifdef __cplusplus
}
#endif
