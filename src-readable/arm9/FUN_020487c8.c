// FUN_020487c8 - readable. matched: src/arm9/FUN_020487c8.c
/* Apply a ground-zone parameter to the technique model's render handle if bound. */
#include <psz_stage_ext.h>

void TechModel_ApplyGroundZone(TechModelHandle *model_obj, u32 zone_val)
{
    s32 render_id = model_obj->render_handle;
    if (render_id)
        StageExt_SetGroundZone(render_id, zone_val);
}
