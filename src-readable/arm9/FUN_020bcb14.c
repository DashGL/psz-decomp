// FUN_020bcb14 - readable. matched: src/arm9/FUN_020bcb14.c
/* Destroy a quadtree in place, freeing its node array if allocated. */
#include <psz_engine_v4.h>

QuadTree *QuadTree_Dtor(QuadTree *tree)
{
    tree->vtbl = ENG4_VTBL_PTR(g_QuadTreeVtbl);
    tree->node_count = 0;
    if (tree->nodes) {
        psz_free_block(tree->nodes);
        tree->nodes = 0;
    }
    return tree;
}
