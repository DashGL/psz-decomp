// FUN_020469d4 - readable. matched: src/arm9/FUN_020469d4.c
/* Convert an AnimClip's integer frame duration into 12-bit fixed-point fx32 ticks. */
#include <psz_combat.h>

fx32 AnimClip_GetDurationFx(AnimClip *clip)
{
    return clip->data->duration_frames << FX32_SHIFT;
}
