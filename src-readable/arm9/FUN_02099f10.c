// FUN_02099f10 - readable. matched: src/arm9/FUN_02099f10.c
/* Release the embedded collider shape of a FieldZoneShape and return self. */
#include <psz_world_fx.h>

void *FieldZoneShape_Dtor(void *zone_shape)
{
    ColliderShape_Release(zone_shape);
    return zone_shape;
}
