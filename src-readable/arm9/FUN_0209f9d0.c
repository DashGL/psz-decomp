// FUN_0209f9d0 - readable. matched: src/arm9/FUN_0209f9d0.c
/* Deleting destructor for WorldFxProp; runs StageObjBase_Dtor and frees memory. */
#include <psz_world_fx.h>

void *WorldFxProp_DeletingDtor(void *prop)
{
    StageObjBase_Dtor(prop);
    psz_delete(prop);
    return prop;
}
