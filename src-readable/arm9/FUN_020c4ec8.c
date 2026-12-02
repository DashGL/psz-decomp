// FUN_020c4ec8 - readable. matched: src/arm9/FUN_020c4ec8.c
/* Return the error code from the global SaveTaskContext, or SAVETASK_ERR_UNAVAILABLE (105). */
#include <psz_engine.h>

u32 SaveTask_GetErrorCode(void)
{
    SaveTaskContext *ctx = g_SaveTaskCtx;

    if (ctx)
        return ctx->error_code;
    return SAVETASK_ERR_UNAVAILABLE;
}
