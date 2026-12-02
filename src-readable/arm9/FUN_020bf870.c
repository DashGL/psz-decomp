// FUN_020bf870 - readable. matched: src/arm9/FUN_020bf870.c
/* Query a 2D collision shape's center and expand it to a 3D XZ vector with Y = 0. */
#include <psz_engine_v4.h>

void Col2DShape_GetCenterVec3(const void *shape, VecFx32 *out_pos)
{
    Col2DVec2 center_2d;

    Col2DShape_GetCenter2D(shape, &center_2d);
    out_pos->x = center_2d.x;
    out_pos->y = 0;
    out_pos->z = center_2d.y;
}
