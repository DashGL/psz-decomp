// FUN_020bf44c - readable. matched: src/arm9/FUN_020bf44c.c
/* Copy a 36-byte shape geometry block into a ColPayload's indexed shape entry. */
#include <psz_engine_ext.h>

void ColPayload_CopyShapeBlock(ColPayload *rec, s32 shape_idx, const ColShapeGeom *src_geom)
{
    ColShapeGeom *dst_geom = &rec->storage.shapes[shape_idx].geom;

    dst_geom->shape_type = src_geom->shape_type;
    dst_geom->body = src_geom->body;
}
