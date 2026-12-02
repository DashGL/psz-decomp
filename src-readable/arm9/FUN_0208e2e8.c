// FUN_0208e2e8 - readable. matched: src/arm9/FUN_0208e2e8.c
/* Destroy the owned child list and release both optional backing buffers of a NetWallMesh. */
#include <psz_net.h>

NetMeshObj *NetWallMesh_Dtor(NetMeshObj *mesh)
{
    void *child = mesh->child_list;

    if (child) {
        if (child) {
            NetMeshList_Dtor(child);
            psz_delete(child);
        }
        mesh->child_list = 0;
    }
    if (mesh->buf_b) {
        psz_delete_buf(mesh->buf_b);
        mesh->buf_b = 0;
    }
    if (mesh->buf_a) {
        psz_delete_buf(mesh->buf_a);
        mesh->buf_a = 0;
    }
    return mesh;
}
