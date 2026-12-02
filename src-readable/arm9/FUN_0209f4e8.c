// FUN_0209f4e8 - readable. matched: src/arm9/FUN_0209f4e8.c
/* Non-deleting destructor for WorldFxEntity; runs StageObjBase_Dtor and returns self. */
#include <psz_world_fx.h>

void *WorldFxEntity_Dtor(void *entity)
{
    StageObjBase_Dtor(entity);
    return entity;
}
