// FUN_020c5294 - readable. matched: src/arm9/FUN_020c5294.c
/* Consume and return the next control bit from a PRS stream, refilling 8 bits when exhausted. */
#include <psz_engine_ext.h>

s32 Prs_ReadBit(PrsDecompCtx *decomp)
{
    s32 next_bit;

    if (--decomp->ctrl_left == 0) {
        decomp->ctrl = Prs_ReadByteXor(decomp);
        decomp->ctrl_left = PRS_CTRL_BITS;
    }
    next_bit = decomp->ctrl & 1;
    decomp->ctrl >>= 1;
    return next_bit;
}
