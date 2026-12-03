// FUN_020e0544 - readable. matched: src/arm9/FUN_020e0544.c
/* Clear the stored DWC error state unless a fatal error is latched. */
#include "psz_upper_v4.h"

void DwcError_Clear(void)
{
    if (g_DwcErrorState.err_type != DWC_ERROR_FATAL) {
        g_DwcErrorState.err_type = 0;
        g_DwcErrorState.err_code = 0;
    }
}
