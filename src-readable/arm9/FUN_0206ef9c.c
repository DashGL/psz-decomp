// FUN_0206ef9c - readable. matched: src/arm9/FUN_0206ef9c.c
/* Update a field unit's facing yaw and dispatch its virtual facing command when the owner handle is unblocked. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldUnit_CommandFacing(G8CommandUnit *unit, int yaw, int mode)
{
    if (unit->ctrl && unit->ctrl->owner_handle && !G8OwnerHandle_IsBlocked(unit->ctrl->owner_handle)) {
        unit->facing_yaw = yaw;
        if (unit->state != G8_UNIT_STATE_LOCKED && !G8Unit_IsBusy(unit)) {
            G8Unit_SetSubState(unit, 0);
            unit->on_facing_command(yaw, mode);
        }
    }
}

#ifdef __cplusplus
}
#endif
