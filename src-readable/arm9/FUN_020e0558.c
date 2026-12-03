// FUN_020e0558 - readable. matched: src/arm9/FUN_020e0558.c
/* Return nonzero if any DWC error is currently recorded. */
#include "psz_upper_v4.h"

s32 DwcError_HasError(void)
{
    return g_DwcErrorState.err_type != 0;
}
