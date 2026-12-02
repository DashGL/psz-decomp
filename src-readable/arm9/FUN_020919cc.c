// FUN_020919cc - readable. matched: src/arm9/FUN_020919cc.c
/* Destroy a curve mesh buffer, releasing its owned data buffers and freeing the object memory. */
#include <psz_ui_v4.h>

CurveMeshBuf *CurveMeshBuf_Delete(CurveMeshBuf *mesh_buf)
{
    mesh_buf->vtable = g_CurveMeshVtable;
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
    psz_delete(mesh_buf);
    return mesh_buf;
}
