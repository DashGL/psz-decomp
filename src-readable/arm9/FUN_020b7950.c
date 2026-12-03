// FUN_020b7950 - readable. matched: src/arm9/FUN_020b7950.c
/* Reset actor vtable, invoke virtual teardown hook, destroy base, and free memory. */
#include "psz_upper_v2.h"

#ifdef __cplusplus
extern "C" {
#endif

void *UpperActor_DeletingDtor(UpperActorVtableObj *actor)
{
    UPPER2_SET_VTABLE(actor, g_UpperActorVtable);
    actor->on_destroy();
    UpperActor_BaseDtor(actor);
    psz_delete(actor);
    return actor;
}

#ifdef __cplusplus
}
#endif
