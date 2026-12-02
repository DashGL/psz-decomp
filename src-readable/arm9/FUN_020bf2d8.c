// FUN_020bf2d8 - readable. matched: src/arm9/FUN_020bf2d8.c
/* Construct a 2D collision shape object with invalid owner ID and default shape config. */
#include <psz_engine_v4.h>

Col2DShapeObj *Col2DShapeObj_Ctor(Col2DShapeObj *obj)
{
    obj->owner_id = COL2D_HANDLE_INVALID;
    obj->flags = 0;
    obj->layer_mask = 0;
    Col2DShape_InitDefault(&obj->shape, ENG4_TO_PTR(g_Col2DShapeDefault));
    return obj;
}
