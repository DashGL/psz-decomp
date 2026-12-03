// FUN_020c51dc - readable. matched: src/arm9/FUN_020c51dc.c
/* Decompress a PRS LZ77 stream from src into dst using ctx's bit-reader state and return the output byte count. */
#include "psz_game_v10.h"

u32 Prs_Decompress(G10PrsCtx *ctx, u8 *dst, u8 *src)
{
    u8 *out;
    int offset;
    int copy_len;

    ctx->ctrl_left = 1;
    ctx->ctrl_byte = 0;
    ctx->src = src;
    out = dst;
    for (;;) {
        while (G10_PrsReadBit(ctx))
            *out++ = G10_PrsReadByte(ctx);
        if (G10_PrsReadBit(ctx)) {
            u32 low_byte = G10_PrsReadByte(ctx);
            u32 high_byte = G10_PrsReadByte(ctx);
            if ((high_byte | low_byte) == 0)
                break;
            offset = (high_byte << 5) + (low_byte >> 3) - G10_PRS_LONG_OFFSET_BASE;
            if (low_byte & G10_PRS_LONG_LEN_MASK)
                copy_len = (low_byte & G10_PRS_LONG_LEN_MASK) + 2;
            else
                copy_len = G10_PrsReadByte(ctx) + G10_PRS_EXT_LEN_BIAS;
        } else {
            int bit_hi = G10_PrsReadBit(ctx);
            int bit_lo = G10_PrsReadBit(ctx);
            copy_len = (bit_hi << 1) + 2 + bit_lo;
            offset = G10_PrsReadByte(ctx) - G10_PRS_SHORT_OFFSET_BASE;
        }
        do {
            *out = out[offset];
            out++;
        } while (--copy_len);
    }
    return out - dst;
}
