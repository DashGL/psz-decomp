// FUN_0208ded4 - readable. matched: src/arm9/FUN_0208ded4.c
/* Zero all five words of a NetAreaMesh object and return its pointer. */
#include <psz_net.h>

NetMeshObj *NetAreaMesh_Init(NetMeshObj *mesh)
{
    mesh->child_list = 0;
    mesh->buf_a = 0;
    mesh->buf_b = 0;
    mesh->mesh_data = 0;
    mesh->mesh_meta = 0;
    return mesh;
}
