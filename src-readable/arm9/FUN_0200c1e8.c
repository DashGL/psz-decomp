// FUN_0200c1e8 - readable. matched: src/arm9/FUN_0200c1e8.c
/* Invoke a local cleanup entry's destructor callback if both object and callback are non-null. */
#include <psz_sdk_arm_v3.h>

void MW_DestroyLocalEntry(MwLocalDtorEntry *entry)
{
    void *obj = entry->object;
    void (*destroy_fn)(void *, s32);

    if (obj && (destroy_fn = entry->destroy))
        destroy_fn(obj, -1);
}
