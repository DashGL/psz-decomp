// FUN_02044864 - readable. matched: src/arm9/FUN_02044864.c
/* Destroy a ColliderBox by releasing its collision handle and returning box. */
#include <psz_model3d.h>

ColliderShape *ColliderBox_Dtor(ColliderShape *box)
{
    ColliderShape_Release(box);
    return box;
}
