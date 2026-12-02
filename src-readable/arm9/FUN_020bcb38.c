// FUN_020bcb38 - readable. matched: src/arm9/FUN_020bcb38.c
/* Deleting destructor for a quadtree: free its node array and delete the container. */
#include <psz_engine_v4.h>

QuadTree *QuadTree_Delete(QuadTree *tree)
{
    tree->vtbl = ENG4_VTBL_PTR(g_QuadTreeVtbl);
    tree->node_count = 0;
    if (tree->nodes) {
        psz_free_block(tree->nodes);
        tree->nodes = 0;
    }
    psz_delete(tree);
    return tree;
}
