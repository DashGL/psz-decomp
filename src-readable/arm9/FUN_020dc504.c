// FUN_020dc504 - readable. matched: src/arm9/FUN_020dc504.c
/* Select the active DWC auto-connect AP slot and return the active step constant (16). */
#include "psz_upper_v3.h"

u32 DwcAc_SelectActiveSlot(DwcAcSlotWork *work)
{
    DwcAc_SelectApSlotInternal(work->active_slot);
    return DWC_AC_STEP_ACTIVE;
}
