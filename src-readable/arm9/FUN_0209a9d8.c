// FUN_0209a9d8 - readable. matched: src/arm9/FUN_0209a9d8.c
/* Clear node coordinates and reset distance sentinels across a MinimapNodeList. */
#include <psz_world_fx.h>

void MinimapNodeList_Reset(void *unused_ctx, MinimapNodeList *node_list)
{
    if (node_list) {
        s32 total_nodes = node_list->node_count;
        s32 node_idx;

        for (node_idx = 0; node_idx < total_nodes; node_idx++) {
            MinimapNode *cur_node = &node_list->nodes[node_idx];
            s32 coord_idx;

            for (coord_idx = 0; coord_idx < MINIMAP_NODE_COORD_COUNT; coord_idx++)
                cur_node->coords[coord_idx] = 0;
            cur_node->dist_sentinel = MINIMAP_DIST_INF;
        }
    }
}
