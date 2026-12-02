// FUN_0209efc8 - readable. matched: src/arm9/FUN_0209efc8.c
/* Check whether a navigation node key is valid and not yet present in the NPC navigation graph. */
#include <psz_ui_v5.h>

s32 NpcNavGraph_CanInsertNode(NpcNavGraph *graph, s16 *node_key)
{
    u32 node_count, node_idx;

    if (NpcNavNode_IsValid(node_key) && !NpcNavGraph_HasNode(graph, node_key)) {
        node_count = NpcNavGraph_GetNodeCount(graph);
        node_idx = 0;
        for (; node_idx < node_count; node_idx++) {
            if (*node_key == graph->nodes[node_idx].node_id)
                break;
        }
        if (node_idx == node_count)
            return 1;
        return 0;
    }
    return 0;
}
