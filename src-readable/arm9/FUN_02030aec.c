// FUN_02030aec - readable. matched: src/arm9/FUN_02030aec.c
/* Invoke virtual destroy on every non-null network mesh entry and free the pointer array. */
#include <psz_stage_col.h>

NetMeshList *NetMeshList_Dtor(NetMeshList *mesh_list)
{
    if (mesh_list->entries) {
        u32 entry_idx;
        for (entry_idx = 0; entry_idx < mesh_list->count; entry_idx++) {
            NetMeshNode *node = mesh_list->entries[entry_idx];
            if (node) {
                NetMeshNode_Destroy(node);
                mesh_list->entries[entry_idx] = 0;
            }
        }
        if (mesh_list->entries) {
            PSZ_FreeBuffer(mesh_list->entries);
            mesh_list->entries = 0;
        }
    }
    return mesh_list;
}
