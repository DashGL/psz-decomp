// FUN_020bc894 - readable. matched: src/arm9/FUN_020bc894.c
/* Copy the three 2D vertex positions of a navigation mesh triangle into out_a, out_b, out_c. */
#include <psz_engine_v4.h>

void NavMesh_GetTriangleVertices(
    NavMesh *mesh, s32 tri_index, NavVec2 *out_a, NavVec2 *out_b, NavVec2 *out_c)
{
    NavTriIndices *tri_table = mesh->triangles.data;
    NavTriIndices *tri = &tri_table[tri_index];
    NavVec2 *vert_table = mesh->vertices.verts;

    NavVec2_Copy(out_a, &vert_table[tri->idx[0]]);
    NavVec2_Copy(out_b, &vert_table[tri->idx[1]]);
    NavVec2_Copy(out_c, &vert_table[tri->idx[2]]);
}
