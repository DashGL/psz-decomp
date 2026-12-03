// FUN_020eb858 - readable. matched: src/arm9/FUN_020eb858.c
/* Static initializer: construct the 40-element zone array and zone coordinate record. */
#include "psz_upper_v4.h"

u32 StaticInit_ZoneCoordAndTable(void)
{
    Upper4_ConstructArray(g_StaticZoneCoordArray, STATIC_ZONE_ARRAY_STRIDE,
                          STATIC_ZONE_ARRAY_COUNT, g_StaticZoneElemCtor, 0);
    return Upper4_ZoneCoordRec_Ctor(g_StaticZoneCoordRec);
}
