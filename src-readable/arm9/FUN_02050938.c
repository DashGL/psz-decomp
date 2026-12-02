// FUN_02050938 - readable. matched: src/arm9/FUN_02050938.c
/* Resolve a StageObjectRef from a StageEntitySpawn's (type, subtype) pair. */
#include <psz_object.h>

void StageObjectManager_ResolveFromEntity(StageObjectRef *out_ref, StageObjectManager *mgr, const StageEntitySpawn *entity)
{
    StageObjectManager_ResolveRef(out_ref, mgr, entity->type, entity->subtype);
}
