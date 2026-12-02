// FUN_0209f074 - readable. matched: src/arm9/FUN_0209f074.c
/* Construct an NPC navigation graph, zero its node and branch slots, and allocate its node and edge pools. */
#include <psz_ui_v5.h>

NpcNavGraph *NpcNavGraph_Ctor(NpcNavGraph *graph)
{
    NpcNavNode *cur_node;
    NpcNavBranch *cur_branch;
    s32 branch_idx;

    graph->cur_x = 0;
    graph->cur_y = 0;
    graph->max_nodes = NPC_NAV_MAX_NODES_DEFAULT;
    graph->flags = 0;
    cur_node = graph->nodes;
    do {
        cur_node->node_id = 0;
        cur_node->cost = 0;
        cur_node++;
    } while (cur_node < graph->nodes + NPC_NAV_SLOT_COUNT);
    cur_branch = graph->branches;
    do {
        cur_branch->node_a = 0;
        cur_branch->node_b = 0;
        cur_branch++;
    } while (cur_branch < graph->branches + NPC_NAV_SLOT_COUNT);
    graph->node_pool = 0;
    graph->edge_pool = 0;
    graph->node_pool = NpcPool_AllocAligned(NPC_NAV_NODE_POOL_BYTES, NPC_NAV_POOL_ALIGN);
    Ui_CpuClear16(graph->node_pool, NPC_NAV_NODE_POOL_BYTES);
    graph->edge_pool = NpcPool_AllocAligned(NPC_NAV_EDGE_POOL_BYTES, NPC_NAV_POOL_ALIGN);
    for (branch_idx = 0; branch_idx < NPC_NAV_SLOT_COUNT; branch_idx++) {
        NpcNavBranch_Reset(&graph->branches[branch_idx]);
        graph->branches[branch_idx].state = 0;
    }
    return graph;
}
