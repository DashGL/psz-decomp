// FUN_02044bac - readable. matched: src/arm9/FUN_02044bac.c
/* Initialize a ColliderShapeDesc to shape_type = -1 and zero parameters. */
#include <psz_model3d.h>

ColliderShapeDesc *ColliderShapeDesc_Init(ColliderShapeDesc *desc)
{
    desc->shape_type = COLLIDER_HANDLE_NONE;
    desc->dim_a = 0;
    desc->dim_b = 0;
    return desc;
}
