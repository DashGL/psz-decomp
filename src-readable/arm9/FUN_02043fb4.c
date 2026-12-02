// FUN_02043fb4 - readable. matched: src/arm9/FUN_02043fb4.c
/* Set sub-part Z rotation angle and clear its custom-matrix flag. */
#include <psz_model3d.h>

void ModelPartList_SetPartRotZ(ModelPartOwner *owner, s32 part_idx, u16 angle)
{
    ModelSubPart *part = &owner->parts[part_idx];

    part->rot_z = angle;
    part->flags &= ~MODEL_PART_FLAG_CUSTOM_MTX;
}
