// FUN_0208e2d0 - readable. matched: src/arm9/FUN_0208e2d0.c
/* Zero all five words of a NetWallMesh object and reset global wall-mesh helper state. */
#include <psz_net.h>

NetMeshObj *NetWallMesh_Init(NetMeshObj *mesh)
{
    mesh->child_list = 0;
    mesh->buf_a = 0;
    mesh->buf_b = 0;
    mesh->mesh_data = 0;
    mesh->mesh_meta = 0;
    NetWallMesh_ResetGlobal();
    return mesh;
}
