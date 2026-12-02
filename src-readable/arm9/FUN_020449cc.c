// FUN_020449cc - readable. matched: src/arm9/FUN_020449cc.c
/* Build a collider box's 2D collision geometry, register it with the manager, and assign its mode. */
#include <psz_stage_v5.h>

void ColliderBox_BindShapeV5(ColBoxObjV5 *box, u32 shape_id, s8 *shape_key)
{
    u32 shape_buf[13];
    ColShapeDefsV5 defs;
    u32 config_words[2];

    ColShape_InitHeaderV5(shape_buf);
    if (!ColliderShape_Build2DGeomV5(shape_buf + 3, &box->geom, &box->pos, box->yaw))
        return;

    ColShape_SetKindV5(shape_buf, COL_BOX_SHAPE_TYPE);
    {
        s32 shape_flags = 0;
        if (STAGE_V5_HAS_FLAG(STAGE_V5_U8(shape_key[1]), COL_BOX_SHAPE_FLAG_A))
            shape_flags |= 1;
        if (STAGE_V5_HAS_FLAG(STAGE_V5_U8(shape_key[1]), COL_BOX_SHAPE_FLAG_B))
            shape_flags |= 2;

        defs = g_ColBoxDefaultsV5;
        defs.flags = shape_flags;
    }
    STAGE_V5_ZERO_BYTES(config_words, COL_BOX_CONFIG_SIZE);
    config_words[1] = shape_id;
    if (ColliderBox_RegisterV5(box, shape_buf, &defs, config_words)) {
        s32 col_mode = STAGE_V5_HANDLE_NONE;
        if (STAGE_V5_IS_EQ_BOOL(shape_key[0], 0))
            col_mode = 0;
        else if (STAGE_V5_IS_EQ_BOOL(shape_key[0], 1))
            col_mode = 1;
        else if (STAGE_V5_IS_EQ_BOOL(shape_key[0], 2))
            col_mode = 2;
        ColMgr_SetModeV5(BoneMgr_GetInstanceV5(), box->handle, col_mode);
    }
}
