// FUN_02044858 - readable. matched: src/arm9/FUN_02044858.c
/* Construct a ColliderBox by initializing its base ColliderShape with pos and rot_y. */
#include <psz_model3d.h>

ColliderShape *ColliderBox_Ctor(ColliderShape *box, const VecFx32 *pos, u32 rot_y)
{
    ColliderShape_Init(box, pos, rot_y);
    return box;
}
