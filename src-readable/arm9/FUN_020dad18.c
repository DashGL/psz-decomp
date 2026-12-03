// FUN_020dad18 - readable. matched: src/arm9/FUN_020dad18.c
/* Record an error code and snapshot the current DWC auto-connect status into the main AC work block. */
#include "psz_upper_v3.h"

void DwcAc_SetErrorAndStatus(u32 error_code)
{
    DwcAcMainWork *work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_MAIN);
    work->error_code = error_code;
    work->last_state = DwcAc_GetStatus();
}
