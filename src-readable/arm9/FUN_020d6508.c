// FUN_020d6508 - readable. matched: src/arm9/FUN_020d6508.c
/* Register the public address callback on a QR2 context, defaulting to the global record. */
#include "psz_upper_v3.h"

void Qr2_RegisterPublicAddrCallback(Qr2Context *ctx, u32 callback)
{
    if (!ctx)
        ctx = g_Qr2DefaultContext;
    ctx->public_address_callback = callback;
}
