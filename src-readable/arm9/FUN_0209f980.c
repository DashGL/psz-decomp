// FUN_0209f980 - readable. matched: src/arm9/FUN_0209f980.c
/* Allocate and construct a 60-byte WorldFxProp instance with its initialization argument. */
#include <psz_net_ext.h>

void *WorldFxProp_Create(void *init_arg)
{
    void *prop = psz_new(WORLD_FX_PROP_SIZE);

    if (prop)
        prop = WorldFxProp_Ctor(prop, init_arg);
    return prop;
}
