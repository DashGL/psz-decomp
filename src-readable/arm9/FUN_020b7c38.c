// FUN_020b7c38 - readable. matched: src/arm9/FUN_020b7c38.c
/* Resolve a live field actor pointer by actor ID when the ID is valid. */
#include <psz_engine_v4.h>

void *FieldActor_ResolveById(s32 actor_id)
{
    if (FieldActorId_IsValid(actor_id))
        return FieldActorSlot_GetActor(FieldActorMgr_FindSlot(g_FieldActorMgr, actor_id));
    return 0;
}
