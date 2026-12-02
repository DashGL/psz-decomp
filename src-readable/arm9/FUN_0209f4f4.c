// FUN_0209f4f4 - readable. matched: src/arm9/FUN_0209f4f4.c
/* Deleting destructor for WorldFxEntity; runs StageObjBase_Dtor and frees memory. */
#include <psz_world_fx.h>

void *WorldFxEntity_DeletingDtor(void *entity)
{
    StageObjBase_Dtor(entity);
    psz_delete(entity);
    return entity;
}
