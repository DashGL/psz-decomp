// FUN_020bca08 - readable. matched: src/arm9/FUN_020bca08.c
/* Test whether a 2D point lies inside or on the boundary of a convex quad. */
#include <psz_engine_v5.h>

s32 Geom2D_PointInQuad(Vec2Fx *pt, Vec2Fx *quad_a, Vec2Fx *quad_b,
                       Vec2Fx *quad_c, Vec2Fx *quad_d)
{
    s32 cross_ab;
    Vec2Fx to_pt_a, edge_ab;
    s32 eps = g_Geom2dQuadEps;

    Geom2D_SubVec(&to_pt_a, pt, quad_a);
    Geom2D_SubVec(&edge_ab, quad_b, quad_a);
    Geom2D_CrossVec(&cross_ab, &to_pt_a, &edge_ab);
    if (ENG5_LT_BOOL(cross_ab, eps))
        return 0;
    {
        s32 cross_bc;
        Vec2Fx to_pt_b, edge_bc;

        Geom2D_SubVec(&to_pt_b, pt, quad_b);
        Geom2D_SubVec(&edge_bc, quad_c, quad_b);
        Geom2D_CrossVec(&cross_bc, &to_pt_b, &edge_bc);
        if (ENG5_LT_BOOL(cross_bc, eps))
            return 0;
    }
    {
        s32 cross_cd;
        Vec2Fx to_pt_c, edge_cd;

        Geom2D_SubVec(&to_pt_c, pt, quad_c);
        Geom2D_SubVec(&edge_cd, quad_d, quad_c);
        Geom2D_CrossVec(&cross_cd, &to_pt_c, &edge_cd);
        if (ENG5_LT_BOOL(cross_cd, eps))
            return 0;
    }
    {
        s32 cross_da;
        Vec2Fx to_pt_d, edge_da;

        Geom2D_SubVec(&to_pt_d, pt, quad_d);
        Geom2D_SubVec(&edge_da, quad_a, quad_d);
        Geom2D_CrossVec(&cross_da, &to_pt_d, &edge_da);
        if (ENG5_GE_BOOL(cross_da, eps))
            return 1;
    }
    return 0;
}
