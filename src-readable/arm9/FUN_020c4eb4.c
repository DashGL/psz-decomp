// FUN_020c4eb4 - readable. matched: src/arm9/FUN_020c4eb4.c
/* Return the result code from the global SaveTaskContext, or 0 if uninitialized. */
#include <psz_engine.h>

u32 SaveTask_GetResultCode(void)
{
    SaveTaskContext *ctx = g_SaveTaskCtx;

    if (ctx)
        return ctx->result_code;
    return 0;
}
