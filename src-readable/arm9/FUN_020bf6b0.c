// FUN_020bf6b0 - readable. matched: src/arm9/FUN_020bf6b0.c
/* Initialize an axis-aligned box collision shape (type 1) from origin corner, width, and height. */
#include <psz_engine_ext.h>

void ColBox_Init(ColBoxShape *box, const Vec2Ext *origin_pt, s32 width_val, s32 height_val)
{
    Vec2Ext corner_min;
    Vec2Ext corner_max;

    corner_min = *origin_pt;
    corner_max.x = corner_min.x + width_val;
    corner_max.y = corner_min.y + height_val;
    box->shape_type = COL_SHAPE_TYPE_BOX;
    Vec2Ext_CopyTo(&box->min_pt, &corner_min);
    Vec2Ext_CopyTo(&box->max_pt, &corner_max);
}
