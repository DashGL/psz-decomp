// FUN_020bc750 - readable. matched: src/arm9/FUN_020bc750.c
/* Initialize a 2D bounds rectangle from separate min and max corner pairs and return it. */
#include <psz_engine_ext.h>

Bounds2DExt *Bounds2D_InitFromCorners(Bounds2DExt *bounds, const UVec2Ext *min_pt,
                                      const UVec2Ext *max_pt)
{
    bounds->min_x = min_pt->x;
    bounds->min_y = min_pt->y;
    bounds->max_x = max_pt->x;
    bounds->max_y = max_pt->y;
    return bounds;
}
