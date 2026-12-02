// FUN_02030434 - readable. matched: src/arm9/FUN_02030434.c
/* Bind bounds, banner ID, and collider shape IDs on a stage collider host, then apply state 0. */
#include <psz_stage_v5.h>

void StageColliderHost_InitShapesV5(StageColliderHostV5 *host)
{
    StageObjBoundsV5 *bounds;
    u32 shape_id;

    if (host->col_box || host->col_trigger) {
        bounds = StageColliderHost_GetBoundsV5(host);
        if (bounds) {
            if (host->col_box)
                ColliderShape_SetBoundsV5(host->col_box, bounds->box_bounds, 0);
            if (host->col_trigger)
                ColliderShape_SetBoundsV5(host->col_trigger, bounds->trigger_bounds, 0);
        }
    }
    if (host->banner) {
        shape_id = StageColliderHost_GetBannerIdV5(host);
        StageBanner_BindIdV5(host->banner, shape_id);
    }
    shape_id = StageColliderHost_GetShapeIdV5(host);
    if (host->col_box) {
        StageObjDescV5 *desc = StageObjDesc_FindV5(host->kind);
        ColliderBox_BindShapeV5(host->col_box, shape_id, desc->col_params);
    }
    if (host->col_trigger)
        ColliderTrigger_BindIdV5(host->col_trigger, shape_id);
    StageColliderHost_ApplyStateV5(host, 0);
}
