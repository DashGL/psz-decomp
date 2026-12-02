// FUN_02091fc8 - readable. matched: src/arm9/FUN_02091fc8.c
/* Build the curve mesh geometry when vertex count is positive and cache the build result code. */
#include <psz_ui_v4.h>

s32 CurveMeshBuf_BuildGeometry(CurveMeshBuf *mesh_buf)
{
    s32 vert_count = mesh_buf->vertex_count;
    s32 build_status;

    if (vert_count <= 0)
        return 0;
    build_status = CurveMesh_BuildInternal(mesh_buf, mesh_buf->index_buf, mesh_buf->vertex_buf, vert_count, mesh_buf->work_state, mesh_buf->build_flags);
    mesh_buf->build_result = build_status;
    return build_status;
}
