// FUN_020b2d34 - readable. matched: src/arm9/FUN_020b2d34.c
/* Allocate and construct a stage event hook object from the supplied spawn descriptor. */
#include <psz_ui_v3.h>

void *StageEventHook_Create(void *spawn_desc)
{
    void *hook = psz_new(STAGE_EVENT_HOOK_BYTES);

    if (hook)
        hook = StageEventHook_Ctor(hook, spawn_desc);
    return hook;
}
