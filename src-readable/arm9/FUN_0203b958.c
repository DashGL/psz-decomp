// FUN_0203b958 - readable. matched: src/arm9/FUN_0203b958.c
/* Apply a validated status effect to the player's status timers, or clear ailment if type >= 6. */
#include <psz_stage_ext.h>

s32 PlayerActor_ApplyStatusEffect(PlayerActorExt *actor, s32 status_type, s32 status_level, s32 duration)
{
    if (status_type >= 0 && status_type < PLAYER_STATUS_TYPE_COUNT) {
        if (status_level > 0 && status_level <= PLAYER_STATUS_LEVEL_MAX && duration > 0) {
            PlayerStatusRecord status_rec;
            StageExt_StatusExportState(actor->status_timers, &status_rec);
            status_rec.status_type = status_type;
            status_rec.status_level = status_level;
            status_rec.duration = duration;
            StageExt_StatusImportState(actor->status_timers, &status_rec);
            return 1;
        }
    } else {
        StageExt_StatusClearAilment(actor->status_timers);
        return 1;
    }
    return 0;
}
