// FUN_020df6a0 - readable. matched: src/arm9/FUN_020df6a0.c
/* Return the current status word from the active DWC NetCheck work block. */
#include "psz_upper_v1.h"

u32 DwcNetcheck_GetStatus(void)
{
    return g_DwcNetcheckWork->status;
}
