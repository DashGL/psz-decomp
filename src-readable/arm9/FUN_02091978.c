// FUN_02091978 - readable. matched: src/arm9/FUN_02091978.c
/* Release all owned index, vertex, and auxiliary buffers held by a curve mesh buffer. */
#include <psz_ui_v4.h>

CurveMeshBuf *CurveMeshBuf_ReleaseBuffers(CurveMeshBuf *mesh_buf)
{
    mesh_buf->vtable = g_CurveMeshVtableDat;
    if (!mesh_buf->index_external && mesh_buf->index_buf) {
        psz_delete_buf(mesh_buf->index_buf);
        mesh_buf->index_buf = 0;
    }
    if (!mesh_buf->vertex_external && mesh_buf->vertex_buf) {
        psz_delete_buf(mesh_buf->vertex_buf);
        mesh_buf->vertex_buf = 0;
    }
    if (mesh_buf->aux_buf_b) {
        psz_delete_buf(mesh_buf->aux_buf_b);
        mesh_buf->aux_buf_b = 0;
    }
    if (mesh_buf->aux_buf_a) {
        psz_delete_buf(mesh_buf->aux_buf_a);
        mesh_buf->aux_buf_a = 0;
    }
    return mesh_buf;
}
