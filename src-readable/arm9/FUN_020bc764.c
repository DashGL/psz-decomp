// FUN_020bc764 - readable. matched: src/arm9/FUN_020bc764.c
/* Construct a borrowed navigation vertex array with default bounding extents. */
#include <psz_engine_v4.h>

NavVertexArray *NavVertexArray_Ctor(NavVertexArray *arr, NavVec2 *verts, u32 capacity)
{
    arr->count = 0;
    arr->borrowed = 1;
    arr->capacity = capacity;
    arr->verts = verts;
    NavBounds_SetRange(arr->bounds, ENG4_TO_PTR(g_NavBoundsDefault), ENG4_TO_PTR(g_NavBoundsDefault));
    return arr;
}
