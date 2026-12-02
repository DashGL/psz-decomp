// FUN_020bcb60 - readable. matched: src/arm9/FUN_020bcb60.c
/* Iterate polygon indices from start_idx, testing each triangle against bounds and invoking hit_cb. */
#include <psz_engine_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

bool SpatialTree_VisitIndices(SpatialMeshRefCpp *mesh_ref, int remaining, int start_idx,
                              void *bounds, void *mesh_ctx,
                              bool (*hit_cb)(void *, const int &, void *), void *user_data)
{
    u16 *cursor = &mesh_ref->poly_data->poly_indices[start_idx];

    for (; remaining != 0; cursor++) {
        remaining--;
        int poly_idx = *cursor;
        SpatialVec2Cpp tri_a, tri_b, tri_c;

        SpatialMesh_GetTriangle(mesh_ctx, poly_idx, &tri_a, &tri_b, &tri_c);
        if (SpatialBounds_IntersectsTri(bounds, &tri_a, &tri_b, &tri_c)) {
            int hit_idx = poly_idx;

            if (!hit_cb(mesh_ctx, hit_idx, user_data))
                return false;
        }
    }
    return true;
}

#ifdef __cplusplus
}
#endif
