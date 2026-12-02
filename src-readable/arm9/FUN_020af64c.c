// FUN_020af64c - readable. matched: src/arm9/FUN_020af64c.c
/* Initialize a shop preview model from its request and apply a vertical offset to its anchor position. */
#include <psz_ui_v3.h>

void ShopPreviewModel_InitWithOffset(ShopPreviewModel *model, void *request, fx32 y_offset)
{
    VecFx32 shifted_pos;

    AuraFx_InitFromRequest(model, request, 0);
    model->vertical_offset = y_offset;
    vec3_set(&shifted_pos, model->anchor_pos.x, y_offset + model->anchor_pos.y, model->anchor_pos.z);
    model->anchor_pos = shifted_pos;
}
