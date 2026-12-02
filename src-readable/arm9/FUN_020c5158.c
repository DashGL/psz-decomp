// FUN_020c5158 - readable. matched: src/arm9/FUN_020c5158.c
/* Reset a PrsDecompCtx with ctrl_left=1 and zeroed control byte and buffer pointers. */
#include <psz_engine_ext.h>

void Prs_InitCtx(PrsDecompCtx *decomp)
{
    decomp->ctrl_left = 1;
    decomp->ctrl = 0;
    decomp->src = 0;
    decomp->staging_trigger = 0;
    decomp->staging_buf = 0;
}
