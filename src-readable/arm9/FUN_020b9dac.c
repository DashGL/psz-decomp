// FUN_020b9dac - readable. matched: src/arm9/FUN_020b9dac.c
/* Deleting destructor for an intrusive scene tree node: unlink children/parent and free node. */
#include "psz_upper_v7.h"

UpperTreeNode *TreeNode_DeletingDtor(UpperTreeNode *node)
{
    UPPER7_SET_VTABLE_PTR(node, g_TreeNodeVtable);
    if (UPPER7_CHECK_DESTROYED_BIT(node->flags) == 0) {
        node->flags |= UPPER_NODE_FLAG_DESTROYED;
        TreeNode_DestroyChildren(node);
        if (node->parent) {
            if (node->prev_sibling == node)
                node->parent->first_child = 0;
            else if (node->parent->first_child == node) {
                node->parent->first_child = node->next_sibling;
                node->prev_sibling->next_sibling = 0;
                if (node->next_sibling)
                    node->next_sibling->prev_sibling = node->prev_sibling;
            } else {
                node->prev_sibling->next_sibling = node->next_sibling;
                if (node->next_sibling)
                    node->next_sibling->prev_sibling = node->prev_sibling;
                else
                    node->parent->first_child->prev_sibling = node->prev_sibling;
            }
        }
    }
    Upper_DeleteNode(node);
    return node;
}
