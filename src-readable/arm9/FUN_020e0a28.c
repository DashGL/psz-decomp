// FUN_020e0a28 - readable. matched: src/arm9/FUN_020e0a28.c
/* Process inet state machine and record a clamped fatal AC error if failed. */
#include "psz_upper_v6.h"

s32 DwcInet_ProcessAndCheckFatal(void)
{
    Upper6_DwcInet_Process();
    if (Upper6_DwcInet_IsFatalError()) {
        u32 wcm_err = Upper6_Wcm_GetErrorCode();
        if (wcm_err == DWC_INET_INVALID_ERR_CODE || wcm_err > DWC_INET_MAX_ERR_CODE)
            wcm_err = DWC_INET_MAX_ERR_CODE;
        Upper6_DwcError_Set(DWC_ERROR_AC_ANY, DWC_ECODE_INET_FATAL_BASE - wcm_err);
        DwcInet_Cleanup();
        return 1;
    }
    return 0;
}
