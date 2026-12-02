// FUN_020c34c8 - readable. matched: src/arm9/FUN_020c34c8.c
/* Advance an in-flight async overlay load by polling completion. */
#include <psz_core.h>

void OverlaySlot_Poll(OverlaySlot *slot)
{
    if (slot->loading)
        OverlaySlot_FinishLoad(slot);
}
