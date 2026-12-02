// FUN_020bcb04 - readable. matched: src/arm9/FUN_020bcb04.c
/* Construct an empty spatial quadtree object with its vtable and zeroed node buffer. */
#include <psz_engine_v4.h>

QuadTree *QuadTree_Ctor(QuadTree *tree)
{
    tree->vtbl = ENG4_VTBL_PTR(g_QuadTreeVtbl);
    tree->node_count = 0;
    tree->nodes = 0;
    return tree;
}
