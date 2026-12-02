// FUN_02043fd4 - readable. matched: src/arm9/FUN_02043fd4.c
/* Mark the owner visible and enable drawing on all sub-parts whose visible flag is set. */
#include <psz_model3d.h>

void ModelPartList_ShowAll(ModelPartOwner *owner)
{
    s32 part_idx;

    owner->vis_flags |= MODEL_OWNER_FLAG_PARTS_VIS;
    for (part_idx = 0; part_idx < owner->part_count; part_idx++) {
        ModelSubPart *part = &owner->parts[part_idx];

        if (PSZ_M3D_ENUM_BOOL(part->flags & MODEL_PART_FLAG_VISIBLE))
            part->model->draw_flags |= MODEL3D_FLAG_VISIBLE;
    }
}
