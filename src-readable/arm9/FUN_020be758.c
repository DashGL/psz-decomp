// FUN_020be758 - readable. matched: src/arm9/FUN_020be758.c
/* Test whether the 2D shapes attached to two collision slots intersect. */
#include <psz_engine_v4.h>

s32 Col2D_CompareSlotShapes(void *unused_mgr, const Col2DSlot *slot_a, const Col2DSlot *slot_b)
{
    return Col2D_TestShapePair(&slot_a->shape_obj->shape, &slot_b->shape_obj->shape, 0);
}
