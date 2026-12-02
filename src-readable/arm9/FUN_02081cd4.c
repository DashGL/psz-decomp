// FUN_02081cd4 - readable. matched: src/arm9/FUN_02081cd4.c
/* Mark a stage event record triggered in the global registry when the key's mode kind is 0. */
#include <psz_gameplay_v3.h>

void StageEvent_MarkTriggered(StageEventKey *key)
{
    if (key->mode_kind == 0) {
        u8 *entry = Gp3_StageEventLookup(g_StageEventRegistry, &key->event_id);
        entry[0] |= STAGE_EVENT_FLAG_TRIGGERED;
    }
}
