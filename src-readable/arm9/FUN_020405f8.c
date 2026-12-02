// FUN_020405f8 - readable. matched: src/arm9/FUN_020405f8.c
/* Set the 3D position coordinates at +0x6c..+0x74 of a stage track position record. */
#include <psz_stage_ext.h>

void StageTrack_SetPos(StageTrackPosView *track_pos, s32 pos_x, s32 pos_y, s32 pos_z)
{
    track_pos->pos_x = pos_x;
    track_pos->pos_y = pos_y;
    track_pos->pos_z = pos_z;
}
