// FUN_020d64f4 - readable. matched: src/arm9/FUN_020d64f4.c
/* Register the client message callback on a QR2 context, defaulting to the global record. */
#include "psz_upper_v3.h"

void Qr2_RegisterClientMsgCallback(Qr2Context *ctx, u32 callback)
{
    if (!ctx)
        ctx = g_Qr2DefaultContext;
    ctx->client_message_callback = callback;
}
