// FUN_02043a5c - readable. matched: src/arm9/FUN_02043a5c.c
/* Clamp negative X/Y coordinates to zero, preserve high flag bits, and reset the clip struct. */
#include <psz_stage_ext.h>

void StageCoordClip_ClampAndReset(StageCoordClip *clip)
{
    s32 clamped_x = clip->coord_x;
    s32 clamped_y;
    s8 saved_flags;
    if (clamped_x < 0)
        clamped_x = 0;
    clamped_y = clip->coord_y;
    if (clamped_y < 0)
        clamped_y = 0;
    saved_flags = clip->flags & STAGE_COORD_FLAG_MASK;
    StageExt_CoordClipReset(clip);
    clip->coord_x = clamped_x;
    clip->coord_y = clamped_y;
    clip->flags = saved_flags;
}
