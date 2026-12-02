// FUN_020403a0 - readable. matched: src/arm9/FUN_020403a0.c
/* Zero all six track nodes in a stage track group and clear the group's state word. */
#include <psz_stage_ext.h>

static void StageTrackGroup_InitMidNodes(StageTrackNode *cursor, StageTrackNode *limit)
{
    do {
        StageExt_TrackNodeZero(cursor);
        cursor++;
    } while (cursor < limit);
}

StageTrackGroup *StageTrackGroup_InitNodes(StageTrackGroup *group)
{
    StageExt_TrackNodeZero(&group->primary);
    StageTrackGroup_InitMidNodes(group->mid, group->mid + STAGE_TRACK_MID_COUNT);
    StageExt_TrackNodeZero(&group->tail);
    group->state = 0;
    return group;
}
