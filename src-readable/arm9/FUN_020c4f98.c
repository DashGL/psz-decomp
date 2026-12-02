// FUN_020c4f98 - readable. matched: src/arm9/FUN_020c4f98.c
/* Free the optional work buffer of a SaveTaskContext and clear its pointer and size. */
#include <psz_engine.h>

void SaveTask_FreeWorkBuf(SaveTaskContext *ctx)
{
    if (ctx->work_buf) {
        psz_delete_array(ctx->work_buf);
        ctx->work_buf = 0;
        ctx->work_buf_size = 0;
    }
}
