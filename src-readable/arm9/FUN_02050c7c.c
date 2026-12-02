// FUN_02050c7c - readable. matched: src/arm9/FUN_02050c7c.c
/* Poll the stage model slot's animation handle and latch its state once loading completes. */
#include <psz_gameplay_v2.h>

int StageModelSlot_PollAnimLoaded(StageModelSlot *slot)
{
    if (!slot->loaded_flag) {
        void *anim_ref = slot->anim_handle;
        if (anim_ref && Gp2_StageAnimIsLoaded(anim_ref) == 1) {
            slot->loaded_flag = 1;
            slot->anim_state = Gp2_StageAnimGetState(anim_ref);
            return 1;
        }
    }
    return 0;
}
