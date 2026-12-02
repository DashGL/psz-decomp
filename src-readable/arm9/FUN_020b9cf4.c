// FUN_020b9cf4 - readable. matched: src/arm9/FUN_020b9cf4.c
/* Initialize a numbered intrusive task node and append it to its parent's child list. */
#include <psz_engine_v5.h>

TaskNode *TaskNode_CtorAlt(TaskNode *node, TaskNode *parent_node)
{
    TaskNode *head_child;

    node->vtbl = ENG5_VTBL_PTR(g_TaskNodeVtbl);
    node->flags = 0;
    node->reserved = 0;
    node->next = 0;
    node->parent = parent_node;
    node->first_child = 0;
    node->serial_id = g_TaskNodeNextId;
    g_TaskNodeNextId++;
    if (!parent_node) {
        node->prev = node;
        return node;
    }
    head_child = parent_node->first_child;
    if (head_child) {
        node->prev = head_child->prev;
        head_child->prev->next = node;
        head_child->prev = node;
        return node;
    }
    node->prev = node;
    parent_node->first_child = node;
    return node;
}
