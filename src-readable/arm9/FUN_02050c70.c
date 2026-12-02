// FUN_02050c70 - readable. matched: src/arm9/FUN_02050c70.c
/* Bind a non-null resource pointer to a stage model slot and clear its loaded flag. */
#include <psz_gameplay_v3.h>

void StageModelSlot_BindResource(StageModelSlot *slot, void *resource)
{
    if (resource) {
        slot->anim_handle = resource;
        slot->loaded_flag = 0;
    }
}
