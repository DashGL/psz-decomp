// FUN_020beccc - readable. matched: src/arm9/FUN_020beccc.c
/* Allocate and initialize a collision shape object, register it, and return its handle. */
#include <psz_engine_v4.h>

s32 Col2DMgr_RegisterObject(Col2DMgr *mgr, s32 owner_id, s32 flags, s32 layer_mask, s32 shape_cfg)
{
    s32 assigned = COL2D_HANDLE_INVALID;
    Col2DShapeObj *shape_obj = Col2DPool_AllocShapeObj(Col2DPool_GetInstance());

    if (shape_obj) {
        Col2DShapeObj_Init(shape_obj, owner_id, flags, layer_mask, shape_cfg);
        assigned = Col2DMgr_InsertShapeObj(mgr, shape_obj);
        if (assigned != COL2D_HANDLE_INVALID)
            mgr->active_count++;
    }
    return assigned;
}
