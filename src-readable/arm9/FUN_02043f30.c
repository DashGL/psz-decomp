// FUN_02043f30 - readable. matched: src/arm9/FUN_02043f30.c
/* Copy offset into sub-part part_idx. */
#include <psz_model3d.h>

void ModelPartList_SetPartOffset(ModelPartOwner *owner, u32 part_idx, const VecFx32 *offset)
{
    owner->parts[part_idx].offset = *offset;
}
