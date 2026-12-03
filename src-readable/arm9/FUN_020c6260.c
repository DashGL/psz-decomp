// FUN_020c6260 - readable. matched: src/arm9/FUN_020c6260.c
/* Advance the DS Protect RC4 PRGA state by one step and return the next keystream byte. */
#include "psz_arm9_final_d.h"

u32 FdDsProtect_Rc4NextByte(FdDsProtectRc4Ctx *ctx)
{
    u32 next_x = (ctx->idx_x + 1) & FD_RC4_SBOX_MASK;
    u32 val_x = ctx->sbox[next_x];
    u32 next_y = (val_x + ctx->idx_y) & FD_RC4_SBOX_MASK;
    u32 val_y = ctx->sbox[next_y];

    ctx->idx_x = next_x;
    ctx->idx_y = next_y;
    ctx->sbox[next_y] = FD_AS_U8(val_x);
    ctx->sbox[next_x] = FD_AS_U8(val_y);
    return ctx->sbox[(val_x + val_y) & FD_RC4_SBOX_MASK];
}
