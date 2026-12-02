// FUN_02043ef0 - readable. matched: src/arm9/FUN_02043ef0.c
/* Set sub-part offset and Euler rotation angles and clear its custom-matrix flag. */
#include <psz_model3d.h>

void ModelPartList_SetPartTransform(ModelPartOwner *owner, s32 part_idx, const VecFx32 *offset, u32 rot_x, u16 rot_y, u16 rot_z)
{
    ModelSubPart *part = &owner->parts[part_idx];

    part->offset = *offset;
    part->rot_x = rot_x;
    part->rot_y = rot_y;
    part->rot_z = rot_z;
    part->flags &= ~MODEL_PART_FLAG_CUSTOM_MTX;
}
