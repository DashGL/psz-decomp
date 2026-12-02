// FUN_0204d5cc - readable. matched: src/arm9/FUN_0204d5cc.c
/* Register a circular hit collider for a local player's combo trail if not yet registered. */
#include <psz_stage_v5.h>

void ComboTrail_RegisterColliderV5(ComboTrailObjV5 *trail)
{
    ColVec2V5 center_xz;
    u32 config_words[2];
    FxDesc3WordsV5 col_defs;

    if (BattleActor_IsLocalPlayerV5(trail->owner_id) && trail->col_handle == STAGE_V5_HANDLE_NONE) {
        center_xz.x = trail->pos.x;
        center_xz.y = trail->pos.z;
        trail->col_radius = FX32_ONE;
        ColGeom_MakeCircleV5(&trail->col_geom_kind, &center_xz, FX32_ONE);
        ColShape_InitHeaderV5(trail->col_shape_hdr);
        ColShape_CopyGeomV5(trail->col_shape_body, &trail->col_geom_kind);
        trail->col_scale = FX32_ONE;
        col_defs = g_ComboTrailColDefsV5;
        STAGE_V5_ZERO_BYTES(config_words, COL_BOX_CONFIG_SIZE);
        config_words[1] = trail->owner_id;
        trail->col_handle = ColMgr_RegisterShapeV5(BoneMgr_GetInstanceV5(), trail->col_shape_hdr, 1, &col_defs, config_words);
        ColMgr_SetModeV5(BoneMgr_GetInstanceV5(), trail->col_handle, 0);
    }
}
