// FUN_020c4dc0 - readable. matched: src/arm9/FUN_020c4dc0.c
/* Forward an event argument to the active global SaveTaskContext if initialized. */
#include <psz_engine.h>

void SaveTask_Notify(u32 event_arg)
{
    SaveTaskContext *ctx = g_SaveTaskCtx;

    if (ctx)
        SaveTask_DispatchEvent(ctx, event_arg);
}
