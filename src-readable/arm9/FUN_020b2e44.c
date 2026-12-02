// FUN_020b2e44 - readable. matched: src/arm9/FUN_020b2e44.c
/* Evaluate slot 6 of a stage event hook's vtable when selector is zero, normalizing to 0 or 1. */
#include <psz_ui_v3.h>

s32 StageEventHook_QueryPrimary(UiV3_QueryVtableObj *hook, s32 selector)
{
    if (selector == STAGE_EVENT_PRIMARY_SELECTOR) {
        UiV3_VirtualQueryFn *query_vt = hook->vtable;

        if (query_vt[6](hook))
            return 1;
    }
    return 0;
}
