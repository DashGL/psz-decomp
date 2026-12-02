// FUN_020338e4 - readable. matched: src/arm9/FUN_020338e4.c
/* Release a loaded stage animation slot handle and clear its playback state and loaded bit. */
#include <psz_stage_col.h>

void StageAnimSlot_Reset(StageAnimSlot *anim_slot)
{
    if (anim_slot->loaded)
        StageAnim_ReleaseHandle(anim_slot->anim_handle);
    anim_slot->playback_state = 0;
    anim_slot->loaded = 0;
}
