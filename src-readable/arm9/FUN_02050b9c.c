// FUN_02050b9c - readable. matched: src/arm9/FUN_02050b9c.c
/* Increment a stage model slot's reference count, binding its resource and model ID on first acquire. */
#include <psz_gameplay_v3.h>

int StageModelSlot_Acquire(StageModelSlot *slot, void *resource, u16 model_id)
{
    if (resource) {
        u32 refs = slot->ref_count;
        if (!refs) {
            slot->model_id = model_id;
            slot->ref_count++;
            StageModelSlot_BindResource(slot, resource);
            return 1;
        }
        slot->ref_count = refs + 1;
        return 1;
    }
    return 0;
}
