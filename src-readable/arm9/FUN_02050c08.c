// FUN_02050c08 - readable. matched: src/arm9/FUN_02050c08.c
/* Release the stage model slot's animation handle when loaded and clear its active state. */
#include <psz_gameplay_v2.h>

void StageModelSlot_ReleaseAnim(StageModelSlot *slot)
{
    void *anim_ref = slot->anim_handle;
    if (anim_ref && slot->loaded_flag) {
        Gp2_StageAnimRelease(anim_ref);
        slot->anim_state = 0;
        slot->loaded_flag = 0;
    }
}
