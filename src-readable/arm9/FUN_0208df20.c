// FUN_0208df20 - readable. matched: src/arm9/FUN_0208df20.c
/* Update the owned NetAreaMesh child list when initialized. */
#include <psz_net.h>

void NetAreaMesh_Update(NetMeshObj *mesh)
{
    if (mesh->child_list)
        NetMeshList_Update(mesh->child_list);
}
