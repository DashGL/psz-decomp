// FUN_02046d88 - readable. matched: src/arm9/FUN_02046d88.c
/* Release an aura effect slot set via its virtual destructor when non-null. */
#include <psz_stage_v3.h>

void AuraFxSlotSet_ReleaseOpt(AuraFxSlotSetV3 *slot_set)
{
    if (slot_set)
        AuraFxSlotSet_VirtualDeleteV3(slot_set);
}
