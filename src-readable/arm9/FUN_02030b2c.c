// FUN_02030b2c - readable. matched: src/arm9/FUN_02030b2c.c
/* Tick every idle network mesh node in the list via virtual slot 0. */
#include <psz_stage_col.h>

#ifdef __cplusplus
extern "C" {
#endif

void NetMeshList_Update(NetMeshVirtualList *mesh_list)
{
    if (mesh_list->entries) {
        u32 entry_idx;
        for (entry_idx = 0; entry_idx < mesh_list->count; entry_idx++) {
            NetMeshVirtualNode *node = mesh_list->entries[entry_idx];
            if (node) {
                int is_idle = (node->state == 0);
                if (is_idle)
                    node->OnUpdate();
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
