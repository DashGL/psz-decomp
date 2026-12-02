// FUN_02043f94 - readable. matched: src/arm9/FUN_02043f94.c
/* Set sub-part Y rotation angle and clear its custom-matrix flag. */
#include <psz_model3d.h>

void ModelPartList_SetPartRotY(ModelPartOwner *owner, s32 part_idx, u16 angle)
{
    ModelSubPart *part = &owner->parts[part_idx];

    part->rot_y = angle;
    part->flags &= ~MODEL_PART_FLAG_CUSTOM_MTX;
}
