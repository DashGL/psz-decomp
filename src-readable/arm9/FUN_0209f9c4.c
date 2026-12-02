// FUN_0209f9c4 - readable. matched: src/arm9/FUN_0209f9c4.c
/* Non-deleting destructor for WorldFxProp; runs StageObjBase_Dtor and returns self. */
#include <psz_world_fx.h>

void *WorldFxProp_Dtor(void *prop)
{
    StageObjBase_Dtor(prop);
    return prop;
}
