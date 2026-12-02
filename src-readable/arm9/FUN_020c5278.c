// FUN_020c5278 - readable. matched: src/arm9/FUN_020c5278.c
/* Advance the PRS input stream (wrapping into staging_buf at staging_trigger) and XOR-decode one byte. */
#include <psz_engine_ext.h>

s32 Prs_ReadByteXor(PrsDecompCtx *decomp)
{
    if (decomp->src == decomp->staging_trigger)
        decomp->src = decomp->staging_buf;
    return *decomp->src++ ^ PRS_XOR_KEY;
}
