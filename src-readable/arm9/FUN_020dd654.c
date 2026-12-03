// FUN_020dd654 - readable. matched: src/arm9/FUN_020dd654.c
/* Check whether a DWC login ID record matches the console's own authentic or pseudo NVRAM ID. */
#include "psz_upper_v8.h"

u32 DwcAcc_IsOwnLoginId(const void *login_id)
{
    DwcAccConsoleIdentity console_id;
    Dwc_GetOwnLoginId(&console_id);
    if (console_id.valid) {
        if (DwcAcc_ReadLoginIdU64(login_id) == console_id.authentic_id)
            return 1;
        return 0;
    }
    if (DwcAcc_ReadLoginIdU64(login_id) == console_id.pseudo_id)
        return 1;
    return 0;
}
