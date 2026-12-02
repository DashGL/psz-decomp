// FUN_020bf818 - readable. matched: src/arm9/FUN_020bf818.c
/* Write the center point of a circle, box, or capsule collision shape into out_center. */
#include <psz_engine_ext.h>

void ColShape_GetCenter(const ColShapeUnion *shape, Vec2Ext *out_center)
{
    switch (shape->shape_type) {
    case COL_SHAPE_TYPE_CIRCLE:
        Vec2Ext_CopyTo(out_center, &shape->pt_a);
        break;
    case COL_SHAPE_TYPE_BOX:
        out_center->x = (shape->pt_a.x + shape->pt_b.x) / 2;
        out_center->y = (shape->pt_a.y + shape->pt_b.y) / 2;
        break;
    case COL_SHAPE_TYPE_CAPSULE:
        Vec2Ext_CopyTo(out_center, &shape->pt_a);
        break;
    default:
        out_center->x = g_ColDefaultCenter[6];
        out_center->y = g_ColDefaultCenter[7];
        break;
    }
}
