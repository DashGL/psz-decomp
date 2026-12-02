// FUN_020bc7b4 - readable. matched: src/arm9/FUN_020bc7b4.c
/* Initialize a spatial query state with cleared flags, active=1, and lower/upper bounds. */
#include <psz_engine_ext.h>

void SpatialQuery_InitState(SpatialQueryState *query, u32 lower_val, u32 upper_val)
{
    query->flags = 0;
    query->active = 1;
    query->upper_bound = upper_val;
    query->lower_bound = lower_val;
}
