// FUN_020e1a08 - readable. matched: src/arm9/FUN_020e1a08.c
/* Forward non-ignored GameSpy GP error codes to the DWC login error handler. */
#include "psz_upper_v4.h"

void DwcLogin_OnGpError(void *gp_conn, const DwcGpErrorArg *error_arg)
{
    s32 err_code = error_arg->err_code;
    if (err_code != DWC_GP_ERR_IGNORED_A && err_code != DWC_GP_ERR_IGNORED_B && err_code != DWC_GP_ERR_IGNORED_C)
        Upper4_DwcLogin_HandleGpError(3);
}
