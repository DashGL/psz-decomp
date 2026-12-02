// FUN_02091f20 - readable. matched: src/arm9/FUN_02091f20.c
/* Destroy an extended curve mesh buffer, freeing all ten extra buffers, base buffers, and object. */
#include <psz_ui_v4.h>

CurveMeshBuf *CurveMeshExt_Delete(CurveMeshBuf *mesh_buf)
{
    mesh_buf->vtable = g_CurveMeshExtVtable;
    if (mesh_buf->ext_buf_3) {
        psz_delete_buf(mesh_buf->ext_buf_3);
        mesh_buf->ext_buf_3 = 0;
    }
    if (mesh_buf->ext_buf_2) {
        psz_delete_buf(mesh_buf->ext_buf_2);
        mesh_buf->ext_buf_2 = 0;
    }
    if (mesh_buf->ext_buf_1) {
        psz_delete_buf(mesh_buf->ext_buf_1);
        mesh_buf->ext_buf_1 = 0;
    }
    if (mesh_buf->ext_buf_9) {
        psz_delete_buf(mesh_buf->ext_buf_9);
        mesh_buf->ext_buf_9 = 0;
    }
    if (mesh_buf->ext_buf_8) {
        psz_delete_buf(mesh_buf->ext_buf_8);
        mesh_buf->ext_buf_8 = 0;
    }
    if (mesh_buf->ext_buf_7) {
        psz_delete_buf(mesh_buf->ext_buf_7);
        mesh_buf->ext_buf_7 = 0;
    }
    if (mesh_buf->ext_buf_6) {
        psz_delete_buf(mesh_buf->ext_buf_6);
        mesh_buf->ext_buf_6 = 0;
    }
    if (mesh_buf->ext_buf_5) {
        psz_delete_buf(mesh_buf->ext_buf_5);
        mesh_buf->ext_buf_5 = 0;
    }
    if (mesh_buf->ext_buf_4) {
        psz_delete_buf(mesh_buf->ext_buf_4);
        mesh_buf->ext_buf_4 = 0;
    }
    if (mesh_buf->ext_buf_0) {
        psz_delete_buf(mesh_buf->ext_buf_0);
        mesh_buf->ext_buf_0 = 0;
    }
    CurveMeshBuf_Dtor(mesh_buf);
    psz_delete(mesh_buf);
    return mesh_buf;
}
