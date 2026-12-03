// FUN_020e34fc - readable. matched: src/arm9/FUN_020e34fc.c
/* Cancel active matchmaking if cancellation is permitted, returning 1 on success. */
#include "psz_upper_v4.h"

s32 DwcMatch_TryCancel(void)
{
    if (Upper4_DwcMatch_CanCancel()) {
        Upper4_DwcMatch_CancelInternal();
        return 1;
    }
    return 0;
}
