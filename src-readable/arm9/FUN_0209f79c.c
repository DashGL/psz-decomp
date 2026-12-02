// FUN_0209f79c - readable. matched: src/arm9/FUN_0209f79c.c
/* Decrement a positive entity timer and run the base stage-object update. */
#include <psz_world_fx.h>

void WorldFxEntity_UpdateTimer(WorldFxEntity *entity)
{
    if (entity->timer > 0)
        entity->timer--;
    StageObjBase_Update(entity);
}
