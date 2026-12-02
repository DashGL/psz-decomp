// FUN_02043f48 - readable. matched: src/arm9/FUN_02043f48.c
/* Copy a custom 3x3 rotation matrix into sub-part part_idx and mark it active. */
#include <psz_model3d.h>

void ModelPartList_SetPartRotMtx(ModelPartOwner *owner, s32 part_idx, const MtxFx33 *rot_mtx)
{
    ModelSubPart *part = &owner->parts[part_idx];

    part->rot_mtx = *rot_mtx;
    part->flags |= MODEL_PART_FLAG_CUSTOM_MTX;
}
