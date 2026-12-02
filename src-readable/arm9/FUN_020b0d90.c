// FUN_020b0d90 - readable. matched: src/arm9/FUN_020b0d90.c
/* Update a stage projectile's spatial circle collider, walk overlapping hits, and dispatch actions 35 or 36. */
#include <psz_ui_v6.h>

void StageProjFx_SweepSpatialHits(StageProjFxObj *proj, VecFx32 *center_pos)
{
    SpatialHitNode *node;

    proj->circle_center.x = center_pos->x;
    proj->circle_center.y = center_pos->z;
    UiV6_CircleShapeInit(proj->col_shape, &proj->circle_center, proj->circle_rad);
    UiV6_SpatialSetCircleShape(UiV6_SpatialMgrGet(), proj->col_handle, 0, proj->col_shape);
    node = UiV6_SpatialQueryHits(UiV6_SpatialMgrGet(), proj->col_handle);
    while (node) {
        SpatialHitEntry *entry = &node->entry;
        if (entry && (entry->entry_flags & 1u)) {
            switch (proj->active_state) {
            case 1:
                StageProjFx_ApplyHitAndSpawnFx(proj, entry, STAGE_PROJ_HIT_ACTION_A);
                break;
            case 2:
                StageProjFx_ApplyHitAndSpawnFx(proj, entry, STAGE_PROJ_HIT_ACTION_B);
                break;
            }
        }
        node = node->next;
    }
}
