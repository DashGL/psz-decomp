// FUN_020a3a30 - readable. matched: src/arm9/FUN_020a3a30.c
/* Arm the active relay trigger slot when the relay is armed and the slot is idle. */
#include <psz_ui_v2.h>

void StageRelaySwitch_TriggerSlot(StageRelaySwitch *relay_sw)
{
    if (relay_sw->relay_state == STAGE_RELAY_STATE_ARMED &&
        !StageChildTrigger_IsActive(&relay_sw->slot_active))
        StageChildTrigger_Arm(&relay_sw->slot_active, 1, 0);
}
