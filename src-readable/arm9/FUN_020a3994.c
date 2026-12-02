// FUN_020a3994 - readable. matched: src/arm9/FUN_020a3994.c
/* Query the active state of the relay switch trigger slot selected by query_mode. */
#include <psz_ui_v2.h>

s32 StageRelaySwitch_QuerySlot(StageRelaySwitch *relay_sw, s32 query_mode)
{
    if (query_mode == STAGE_RELAY_MODE_PRIMARY) {
        if (StageChildTrigger_IsActive(&relay_sw->slot_primary))
            return 1;
    } else if (query_mode == STAGE_RELAY_MODE_ACTIVE) {
        if (StageChildTrigger_IsActive(&relay_sw->slot_active))
            return 1;
    } else if (query_mode == STAGE_RELAY_MODE_INACTIVE) {
        if (!StageChildTrigger_IsActive(&relay_sw->slot_active))
            return 1;
    } else if (query_mode == STAGE_RELAY_MODE_AUX) {
        if (StageChildTrigger_IsActive(&relay_sw->slot_aux))
            return 1;
    } else if (query_mode == STAGE_RELAY_MODE_ALT) {
        if (StageChildTrigger_IsActive(&relay_sw->slot_alt))
            return 1;
    }
    return 0;
}
