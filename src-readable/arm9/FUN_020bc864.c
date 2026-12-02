// FUN_020bc864 - readable. matched: src/arm9/FUN_020bc864.c
/* Destroy a navigation mesh by releasing its quadtree, triangle buffer, and vertex buffer. */
#include <psz_engine_v4.h>

NavMesh *NavMesh_Dtor(NavMesh *mesh)
{
    Eng4VtblObj *qt = mesh->quadtree;

    ENG4_SAFE_DESTROY_V1_2X(qt);
    NavBuf_ReleaseTriangles(&mesh->triangles);
    NavBuf_ReleaseVertices(ENG4_TO_PTR(&mesh->vertices));
    return mesh;
}
