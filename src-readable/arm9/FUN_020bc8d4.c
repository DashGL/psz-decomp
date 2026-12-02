// FUN_020bc8d4 - readable. matched: src/arm9/FUN_020bc8d4.c
/* Dispatch a spatial query through the tree's root node vtable when the root node is present. */
#include <psz_engine_ext.h>

s32 SpatialTree_Query(SpatialTree *tree, void *bounds, SpatialHitCallback hit_cb, void *user_data)
{
    SpatialNodeObj *root = tree->root_node;

    if (root == 0)
        return 0;
    return root->vtable->query(root, tree, bounds, hit_cb, user_data);
}
