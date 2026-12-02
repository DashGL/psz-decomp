// FUN_02044024 - readable. matched: src/arm9/FUN_02044024.c
/* Clear owner visibility and hide every sub-part model. */
#include <psz_model3d.h>

void ModelPartList_HideAll(ModelPartOwner *owner)
{
    s32 part_idx;

    owner->vis_flags &= ~MODEL_OWNER_FLAG_PARTS_VIS;
    for (part_idx = 0; part_idx < owner->part_count; part_idx++)
        owner->parts[part_idx].model->draw_flags &= ~MODEL3D_FLAG_VISIBLE;
}
