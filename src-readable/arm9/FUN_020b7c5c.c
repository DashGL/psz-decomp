// FUN_020b7c5c - readable. matched: src/arm9/FUN_020b7c5c.c
/* Return 1 if actor_id resolves to an existing and active target unit. */
#include <psz_engine_v2.h>

s32 TargetUnit_IsActiveById(s32 actor_id)
{
    void *found = TargetUnit_LookupById(actor_id);

    if (found) {
        if (!Actor_IsInactive(found))
            return 1;
        return 0;
    }
    return 0;
}
