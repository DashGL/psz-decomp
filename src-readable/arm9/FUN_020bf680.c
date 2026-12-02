// FUN_020bf680 - readable. matched: src/arm9/FUN_020bf680.c
/* Initialize a circle collision shape (type 0) with the given 2D center and radius. */
#include <psz_engine_ext.h>

void ColCircle_Init(ColCircleShape *circle, const Vec2Ext *center_pt, u32 radius_val)
{
    circle->shape_type = COL_SHAPE_TYPE_CIRCLE;
    Vec2Ext_CopyTo(&circle->center, center_pt);
    circle->radius = radius_val;
}
