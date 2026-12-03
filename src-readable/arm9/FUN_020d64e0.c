// FUN_020d64e0 - readable. matched: src/arm9/FUN_020d64e0.c
/* Register the NAT negotiation callback on a QR2 context, defaulting to the global record. */
#include "psz_upper_v3.h"

void Qr2_RegisterNatNegCallback(Qr2Context *ctx, u32 callback)
{
    if (!ctx)
        ctx = g_Qr2DefaultContext;
    ctx->natneg_callback = callback;
}
