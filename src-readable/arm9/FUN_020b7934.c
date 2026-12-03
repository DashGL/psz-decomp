// FUN_020b7934 - readable. matched: src/arm9/FUN_020b7934.c
/* Reset actor vtable, invoke virtual teardown hook, and run base destructor. */
#include "psz_upper_v2.h"

#ifdef __cplusplus
extern "C" {
#endif

void *UpperActor_Dtor(UpperActorVtableObj *actor)
{
    UPPER2_SET_VTABLE(actor, g_UpperActorVtable);
    actor->on_destroy();
    UpperActor_BaseDtor(actor);
    return actor;
}

#ifdef __cplusplus
}
#endif
