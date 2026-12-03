// FUN_020e056c - readable. matched: src/arm9/FUN_020e056c.c
/* Record a DWC error type and code unless a fatal error is already set. */
#include "psz_upper_v4.h"

void DwcError_Set(u32 err_type, s32 err_code)
{
    if (g_DwcErrorState.err_type != DWC_ERROR_FATAL) {
        g_DwcErrorState.err_type = err_type;
        g_DwcErrorState.err_code = err_code;
    }
}
