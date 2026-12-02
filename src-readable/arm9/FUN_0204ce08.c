// FUN_0204ce08 - readable. matched: src/arm9/FUN_0204ce08.c
/* Construct a combo trail object with default vtable, empty bone pairs, and initial collider shape. */
#include <psz_stage_v5.h>

ComboTrailObjV5 *ComboTrail_CtorV5(ComboTrailObjV5 *trail)
{
    s32 pair_idx;

    STAGE_V5_ASSIGN_VTABLE(trail->vtable, g_ComboTrailVtableV5);
    trail->owner_id = STAGE_V5_HANDLE_NONE;
    trail->model = 0;
    trail->active_a = 1;
    trail->active_b = 1;
    trail->bone_a = STAGE_V5_HANDLE_NONE;
    trail->bone_b = 0;
    trail->flag_c = 1;
    trail->yaw = 0;
    trail->pitch = 0;
    trail->state_zero = 0;
    trail->col_radius = 0;
    trail->_unkc4 = 0;
    trail->trail_arg_a = 0;
    trail->trail_arg_b = 0;
    trail->_unkd0 = 0;
    trail->_unkd4 = 0;
    trail->pos.x = 0;
    trail->pos.y = 0;
    trail->pos.z = 0;
    trail->prev_pos.x = 0;
    trail->prev_pos.y = 0;
    trail->prev_pos.z = 0;
    for (pair_idx = 0; pair_idx < FX_V5_TRAIL_PAIR_MAX; pair_idx++) {
        trail->pairs[pair_idx].a = 0;
        trail->pairs[pair_idx].b = 0;
        trail->vals[pair_idx] = STAGE_V5_HANDLE_NONE;
        trail->sub_vals[pair_idx] = 0;
    }
    trail->col_geom_kind = FX_V5_TRAIL_COL_KIND;
    ColShape_InitHeaderV5(trail->col_shape_hdr);
    ColShape_CopyGeomV5(trail->col_shape_body, &trail->col_geom_kind);
    trail->col_scale = FX32_ONE;
    trail->col_handle = STAGE_V5_HANDLE_NONE;
    return trail;
}
