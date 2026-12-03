// FUN_020b2740 - readable. matched: src/arm9/FUN_020b2740.c
/* Iterate queued room work-list nodes, connect compatible opposite-direction edges, and commit links to the graph. */
#include "psz_game_v8.h"

int RoomGraph_BuildLinks(G8RoomGraphBuilder *builder)
{
    u8 edge_buf[G8_ROOM_BUILD_BUF_SIZE];
    int work_idx = 0;
    int total_nodes = builder->work_list->node_count;
    for (; work_idx < total_nodes; work_idx++) {
        G8RoomGraphNode *src_node;
        int dir_id;
        int neighbor_idx;
        if (builder->cur_nodes >= builder->max_nodes)
            return 0;
        src_node = G8RoomPool_GetNode(builder->graph_pool, G8RoomWork_GetNodeIndex(builder->work_list, work_idx));
        if (!src_node)
            return 0;
        dir_id = src_node->dir_id;
        neighbor_idx = G8RoomNode_GetNeighborIdx(src_node, dir_id);
        if (neighbor_idx >= 0) {
            G8RoomGraphNode *dst_node = G8RoomPool_GetNode(builder->graph_pool, neighbor_idx);
            if (dst_node && G8RoomBuilder_CanConnect(builder, src_node, dst_node)) {
                int opp_dir = G8RoomDir_Opposite(dir_id);
                void *matched_slot;
                G8RoomBuilder_InitEdge(builder, edge_buf, dst_node, opp_dir);
                matched_slot = G8RoomPool_FindMatch(edge_buf, builder->graph_pool);
                if (matched_slot) {
                    void *link = G8RoomBuilder_AllocLink(builder, dst_node, opp_dir, matched_slot);
                    if (link)
                        G8RoomBuilder_CommitLink(builder, edge_buf, link);
                }
            }
        }
        if (!G8RoomWork_MarkDone(builder->work_list, work_idx, builder->graph_pool))
            return 0;
    }
    return 1;
}
