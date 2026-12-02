// FUN_0207faa8 - readable. matched: src/arm9/FUN_0207faa8.c
/* Write the trigger metadata's zone_id into the global stage zone slot when mode is 0. */
#include <psz_status.h>

void StageTrigger_ApplyZone(StageTriggerObj *trigger, int mode)
{
    if (mode == 0) {
        StageTriggerMeta *meta = trigger->meta;
        StageZoneGlobal *zone_global = g_StageZoneGlobal;

        zone_global->active_zone = meta->zone_id;
    }
}
