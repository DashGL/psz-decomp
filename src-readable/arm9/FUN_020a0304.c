// FUN_020a0304 - readable. matched: src/arm9/FUN_020a0304.c
/* Return the stage door anchor Y coordinate raised by one fixed-point world unit. */
#include <psz_ui_v2.h>

u32 StageDoorObj_GetRaisedY(StageDoorObj *door)
{
    StageVec3U32 anchor = door->position;

    return anchor.y + STAGE_DOOR_HEIGHT_BIAS;
}
