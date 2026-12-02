// FUN_020a3eb8 - readable. matched: src/arm9/FUN_020a3eb8.c
/* Return the owning StageGateSwitchCpp pointer when the secondary base has bit 6 set. */
#include <psz_ui_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

StageGateSwitchCpp *StageGateSwitch_CastActiveBase(StageGateSecondaryBase *secondary)
{
    StageGateSwitchCpp *owner = 0;

    if (secondary) {
        if (StageGate_TestActiveFlag(secondary->flags) != STAGE_GATE_BOOL_FALSE)
            owner = StageGate_FromSecondary(secondary);
    }
    return owner;
}

#ifdef __cplusplus
}
#endif
