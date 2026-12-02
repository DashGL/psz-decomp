// FUN_020bcaf0 - readable. matched: src/arm9/FUN_020bcaf0.c
/* Allocate and construct a 12-byte spatial quadtree container. */
#include <psz_engine_v4.h>

QuadTree *QuadTree_Create(void)
{
    QuadTree *tree = psz_new(QUADTREE_ALLOC_SIZE);

    if (tree)
        tree = QuadTree_Ctor(tree);
    return tree;
}
