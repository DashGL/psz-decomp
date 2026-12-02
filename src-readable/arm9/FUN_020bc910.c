// FUN_020bc910 - readable. matched: src/arm9/FUN_020bc910.c
/* Test whether a 2D point lies inside or on the boundary of a fixed-point triangle. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 Geom2D_PointInTriangle(const Vec2Fx *pt, const Vec2Fx *tri_a,
                           const Vec2Fx *tri_b, const Vec2Fx *tri_c)
{
    s32 threshold = g_Geom2dTriEps;

    if (ENG5_LT_BOOL(Geom2D_CrossVecCpp(Geom2D_SubVecCpp(pt, tri_a),
                                        Geom2D_SubVecCpp(tri_b, tri_a)).val, threshold))
        return 0;
    if (ENG5_LT_BOOL(Geom2D_CrossVecCpp(Geom2D_SubVecCpp(pt, tri_b),
                                        Geom2D_SubVecCpp(tri_c, tri_b)).val, threshold))
        return 0;
    if (ENG5_GE_BOOL(Geom2D_CrossVecCpp(Geom2D_SubVecCpp(pt, tri_c),
                                        Geom2D_SubVecCpp(tri_a, tri_c)).val, threshold))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
