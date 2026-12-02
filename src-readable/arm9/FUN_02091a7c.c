// FUN_02091a7c - readable. matched: src/arm9/FUN_02091a7c.c
/* Copy a validated vertex array into an owned curve mesh vertex buffer (12 bytes per vertex). */
#include <psz_ui_v4.h>

s32 CurveMeshBuf_CopyVertices(CurveMeshBuf *mesh_buf, const void *src_verts, s32 vert_count)
{
    if (!src_verts)
        return 0;
    if (mesh_buf->vertex_external)
        return 0;
    if (vert_count < 0 || mesh_buf->vertex_count < vert_count)
        return 0;
    Mem_CopyBytes(mesh_buf->vertex_buf, src_verts, vert_count * CURVE_VERTEX_STRIDE);
    return 1;
}
