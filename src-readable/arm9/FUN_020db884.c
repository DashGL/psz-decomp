// FUN_020db884 - readable. matched: src/arm9/FUN_020db884.c
/* Select the DWC auto-connect error code (-50099 or -51099) from the work block's connect flag. */
#include "psz_upper_v3.h"

u32 DwcAc_GetConnectErrorCode(const DwcAcMainWork *work)
{
    if (work->connect_flag == 0)
        return DWC_AC_ERR_CODE_NO_AP;
    else
        return DWC_AC_ERR_CODE_CONNECT_FAIL;
}
