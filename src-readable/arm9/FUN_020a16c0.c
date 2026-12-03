// FUN_020a16c0 - readable. matched: src/arm9/FUN_020a16c0.c
/* Construct a stage debris spawner, allocate its debris piece pool, and attach each piece to the spawner. */
#include <psz_ui_v7.h>

StageDebrisObj *StageDebrisObj_Ctor(StageDebrisObj *debris, void *spawn_desc)
{
    s32 idx;

    FieldObj_InitBase(debris, spawn_desc, STAGE_DEBRIS_OBJ_KIND);
    debris->vtable = g_StageDebrisVtable;
    debris->config = *debris->cfg_ref;
    debris->piece_pool = 0;
    debris->state_a = 0;
    debris->state_b = 0;
    debris->active_idx = 0;
    debris->piece_count = 0;
    if (!*debris->config)
        debris->piece_count = STAGE_DEBRIS_DEFAULT_COUNT;
    else
        debris->piece_count = *debris->config;
    debris->piece_pool = UIV7_AS_PTR(u8, PoolAlloc_Array(debris->piece_count, STAGE_DEBRIS_STRIDE, 8, DebrisPiece_Ctor, DebrisPiece_Dtor));
    if (debris->piece_pool) {
        for (idx = 0; idx < debris->piece_count; idx++) {
            VecFx32 origin_pos;
            s32 byte_off = idx * STAGE_DEBRIS_STRIDE;

            DebrisPiece_SetModel(debris->piece_pool + byte_off, FieldObj_GetModelId(debris));
            origin_pos = debris->position;
            DebrisPiece_SetOrigin(debris->piece_pool + byte_off, &origin_pos);
            StageDebris_AttachPiece(debris, debris->piece_pool + byte_off);
        }
    }
    return debris;
}
