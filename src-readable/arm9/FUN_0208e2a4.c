// FUN_0208e2a4 - readable. matched: src/arm9/FUN_0208e2a4.c
/* Prepare area mesh geometry and allocate and bind its child list object on success. */
#include <psz_net.h>

void NetAreaMesh_Build(NetMeshObj *mesh)
{
    if (NetAreaMesh_Prepare(mesh)) {
        void *list_obj = psz_new(NET_MESH_CHILD_SIZE);

        if (list_obj)
            list_obj = NetMeshList_Ctor(list_obj);
        mesh->child_list = list_obj;
        if (list_obj)
            NetMeshList_Bind(list_obj, &mesh->mesh_data, 0, 0);
    }
}
