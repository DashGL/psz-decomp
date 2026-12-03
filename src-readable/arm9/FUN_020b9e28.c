// FUN_020b9e28 - readable. matched: src/arm9/FUN_020b9e28.c
/* Duplicate base destructor for an intrusive scene tree node: destroy children and unlink. */
#include "psz_upper_v7.h"

UpperTreeNode *TreeNode_DtorDuplicate(UpperTreeNode *node)
{
    UPPER7_SET_VTABLE_PTR(node, g_TreeNodeVtableAlt);
    {
        s32 is_destroyed = UPPER7_NOT_ZERO_BOOL(node->flags & UPPER_NODE_FLAG_DESTROYED);
        if (is_destroyed == 0) {
            UpperTreeNode *parent_node;
            node->flags |= UPPER_NODE_FLAG_DESTROYED;
            TreeNode_DestroyChildren(node);
            parent_node = node->parent;
            if (parent_node) {
                UpperTreeNode *prev_sib = node->prev_sibling;
                if (prev_sib == node)
                    parent_node->first_child = 0;
                else if (parent_node->first_child == node) {
                    UpperTreeNode *next_sib;
                    parent_node->first_child = node->next_sibling;
                    node->prev_sibling->next_sibling = 0;
                    next_sib = node->next_sibling;
                    if (next_sib)
                        next_sib->prev_sibling = node->prev_sibling;
                } else {
                    UpperTreeNode *next_sib;
                    prev_sib->next_sibling = node->next_sibling;
                    next_sib = node->next_sibling;
                    if (next_sib)
                        next_sib->prev_sibling = node->prev_sibling;
                    else
                        node->parent->first_child->prev_sibling = node->prev_sibling;
                }
            }
        }
    }
    return node;
}
