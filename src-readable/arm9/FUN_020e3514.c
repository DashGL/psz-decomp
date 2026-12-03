// FUN_020e3514 - readable. matched: src/arm9/FUN_020e3514.c
/* Return whether an active matchmaking session is eligible for cancellation. */
#include "psz_upper_v6.h"

s32 DwcMatch_CanCancel(void)
{
    if (Upper6_DwcError_HasError())
        return 0;
    if (Upper6_DwcMatch_GetCtrl() == 0 || Upper6_DwcMain_GetState() != DWC_STATE_MATCHING
        || Upper6_DwcMatch_GetCtrl()->suspend_flag)
        return 0;
    return 1;
}
