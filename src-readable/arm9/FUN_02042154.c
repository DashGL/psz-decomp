// FUN_02042154 - readable. matched: src/arm9/FUN_02042154.c
/* Advance all active animation slots, update warp scale interpolation, and tick next link. */
#include <psz_model3d.h>

void Model3D_Update(Model3D *model)
{
    s32 slot_idx;
    Model3DLink *next_link;

    for (slot_idx = 0; slot_idx < MODEL3D_ANIM_SLOT_COUNT; slot_idx++)
        if (model->anim_slots[slot_idx])
            AnimSlotCtrl_Update(model->anim_slots[slot_idx]);

    switch (model->warp_mode) {
    case MODEL3D_WARP_IDLE:
        break;
    case MODEL3D_WARP_HIDDEN:
        model->draw_flags &= ~MODEL3D_FLAG_VISIBLE;
        break;
    case MODEL3D_WARP_OUT:
        if (model->warp_step <= MODEL3D_WARP_MAX_STEP) {
            model->scale_x = model->saved_scale_x >> model->warp_step;
            model->scale_y = model->saved_scale_y << model->warp_step;
            model->scale_z = model->saved_scale_z >> model->warp_step;
            model->warp_step++;
        } else {
            model->draw_flags &= ~MODEL3D_FLAG_VISIBLE;
            model->warp_mode = MODEL3D_WARP_HIDDEN;
        }
        break;
    case MODEL3D_WARP_IN:
        if (model->warp_step <= MODEL3D_WARP_MAX_STEP) {
            model->scale_x = model->saved_scale_x >> (MODEL3D_WARP_MAX_STEP - model->warp_step);
            model->scale_y = model->saved_scale_y * (MODEL3D_WARP_IN_SCALE_BASE - model->warp_step);
            model->scale_z = model->saved_scale_z >> (MODEL3D_WARP_MAX_STEP - model->warp_step);
            model->warp_step++;
        } else
            model->warp_mode = MODEL3D_WARP_IDLE;
        break;
    }

    next_link = model->next;
    if (next_link)
        next_link->vtable->update(next_link);
}
