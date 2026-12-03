// FUN_020db848 - readable. matched: src/arm9/FUN_020db848.c
/* Translate early DWC AC initialization sub-states (0..3) into negative error codes. */
#include "psz_upper_v5.h"

s32 DwcAc_MapInitStateError(u32 init_state)
{
    switch (init_state) {
    case 1:
        return DWC_AC_ERR_INIT_1;
    case 0:
        return DWC_AC_ERR_INIT_0;
    case 2:
        return DWC_AC_ERR_INIT_2;
    case 3:
        return DWC_AC_ERR_INIT_3;
    default:
        return 0;
    }
}
