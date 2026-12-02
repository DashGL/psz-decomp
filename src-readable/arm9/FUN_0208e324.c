// FUN_0208e324 - readable. matched: src/arm9/FUN_0208e324.c
/* Update the owned NetWallMesh child list when initialized. */
#include <psz_net.h>

void NetWallMesh_Update(NetMeshObj *mesh)
{
    if (mesh->child_list)
        NetMeshList_Update(mesh->child_list);
}
