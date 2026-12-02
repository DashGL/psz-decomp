// FUN_0209f480 - readable. matched: src/arm9/FUN_0209f480.c
/* Allocate and construct a 72-byte WorldFxEntity instance with its initialization argument. */
#include <psz_net_ext.h>

void *WorldFxEntity_Create(void *init_arg)
{
    void *entity = psz_new(WORLD_FX_ENTITY_SIZE);

    if (entity)
        entity = WorldFxEntity_Ctor(entity, init_arg);
    return entity;
}
