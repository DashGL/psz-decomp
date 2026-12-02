// FUN_0204ced4 - readable. matched: src/arm9/FUN_0204ced4.c
/* Bind a combo trail to its owner actor, model, weapon key, initial hand position, and collider. */
#include <psz_stage_v5.h>

void ComboTrail_InitFromOwnerV5(ComboTrailObjV5 *trail, u32 owner_id, FxModelObjV5 *model, u8 *weapon_key, u32 arg_a, u32 data_idx, u32 arg_b)
{
    MtxFx43 hand_m43;
    MtxFx33 hand_m33;
    PlayerActorV5 *owner;

    trail->owner_id = owner_id;
    trail->model = model;
    trail->weapon_key[0] = weapon_key[0];
    trail->weapon_key[1] = weapon_key[1];
    trail->weapon_key[2] = weapon_key[2];
    trail->weapon_key[3] = weapon_key[3];
    trail->trail_arg_b = arg_b;
    if (trail->model)
        trail->model->render_flags |= FX_V5_TRAIL_MODEL_FLAG;
    trail->col_radius = 0;
    trail->col_geom_kind = FX_V5_TRAIL_COL_KIND;
    ColShape_InitHeaderV5(trail->col_shape_hdr);
    trail->col_handle = STAGE_V5_SENTINEL_NONE;
    trail->trail_arg_a = arg_a;

    owner = BattleActor_FindByIdV5(trail->owner_id);
    if (owner) {
        if (owner->model) {
            Model3D_GetRootMatrixV5(owner->model, FX_V5_BONE_WEAPON_HAND, &hand_m43, &hand_m33);
            trail->pos.x = hand_m43.m[3][0];
            trail->pos.y = hand_m43.m[3][1];
            trail->pos.z = hand_m43.m[3][2];
        }
        trail->yaw = owner->yaw;
    }
    ComboTrail_LoadBonePairsV5(trail, data_idx);
    ComboTrail_RegisterColliderV5(trail);
}
