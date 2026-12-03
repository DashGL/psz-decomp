// FUN_020e04a4 - readable. matched: src/arm9/FUN_020e04a4.c
/* Return the active DWC error type and optionally write the error code. */
#include "psz_upper_v4.h"

u32 DwcError_GetLastError(s32 *out_code)
{
    if (out_code)
        *out_code = g_DwcErrorState.err_code;
    return g_DwcErrorState.err_type;
}
