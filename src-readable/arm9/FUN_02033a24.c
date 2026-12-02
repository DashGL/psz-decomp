// FUN_02033a24 - readable. matched: src/arm9/FUN_02033a24.c
/* Poll an unloaded stage animation slot and mark its loaded bit when its handle becomes ready. */
#include <psz_stage_col.h>

void StageAnimSlot_PollReady(StageAnimSlot *anim_slot)
{
    if (!anim_slot->loaded)
        if (anim_slot->anim_handle && StageAnim_IsLoaded(anim_slot->anim_handle))
            anim_slot->loaded = 1;
}
