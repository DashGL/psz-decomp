// FUN_020dd740 - readable. matched: src/arm9/FUN_020dd740.c
/* Verify that a DWC user-data record either lacks an authentic ID or matches this console's NVRAM ID. */
#include "psz_upper_v8.h"

s32 DwcAcc_CheckAuthenticUserData(const DwcAccUserData *user_data)
{
    DwcAccConsoleIdentity console_id;
    if (DwcAcc_HasAuthenticId(&user_data->authentic_id) == 0)
        return 1;
    Dwc_GetOwnLoginId(&console_id);
    if (!console_id.valid)
        return 0;
    if (DwcAcc_ReadLoginIdU64(&user_data->authentic_id) == console_id.authentic_id)
        return 1;
    return 0;
}
