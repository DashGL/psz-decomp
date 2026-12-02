// FUN_02043ea4 - readable. matched: src/arm9/FUN_02043ea4.c
/* Toggle visibility on sub-part part_idx and sync its model visible flag with owner state. */
#include <psz_model3d.h>

void ModelPartList_SetPartVisible(ModelPartOwner *owner, s32 part_idx, s32 visible)
{
    ModelSubPart *part = &owner->parts[part_idx];
    Model3D *part_model = part->model;

    if (visible) {
        s32 owner_visible;

        part->flags |= MODEL_PART_FLAG_VISIBLE;
        owner_visible = 1;
        if (!(owner->vis_flags & MODEL_OWNER_FLAG_PARTS_VIS))
            owner_visible = 0;
        if (owner_visible)
            part_model->draw_flags |= MODEL3D_FLAG_VISIBLE;
    } else {
        part->flags &= ~MODEL_PART_FLAG_VISIBLE;
        part_model->draw_flags &= ~MODEL3D_FLAG_VISIBLE;
    }
}
