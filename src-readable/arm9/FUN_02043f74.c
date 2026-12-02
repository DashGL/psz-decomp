// FUN_02043f74 - readable. matched: src/arm9/FUN_02043f74.c
/* Set sub-part X rotation angle and clear its custom-matrix flag. */
#include <psz_model3d.h>

void ModelPartList_SetPartRotX(ModelPartOwner *owner, s32 part_idx, u16 angle)
{
    ModelSubPart *part = &owner->parts[part_idx];

    part->rot_x = angle;
    part->flags &= ~MODEL_PART_FLAG_CUSTOM_MTX;
}
