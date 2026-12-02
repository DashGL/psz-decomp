// FUN_02087f8c - readable. matched: src/arm9/FUN_02087f8c.c
/* Invoke the save completion callback target if the provided context pointer is non-null. */
#include <psz_gameplay_v4.h>

void SaveCallback_DispatchIfValid(void *ctx)
{
    if (ctx)
        Gp4_SaveCallbackInvoke(ctx);
}
