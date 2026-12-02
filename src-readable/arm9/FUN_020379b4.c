// FUN_020379b4 - readable. matched: src/arm9/FUN_020379b4.c
/* Release one reference on an active animation slot and clear its bindings when the count hits zero. */
#include <psz_stage_v4.h>

s32 ResAnimSlot_ReleaseRef(ResAnimSlotV4 *slot)
{
    if (slot->anim_data) {
        slot->ref_count--;
        if (!slot->ref_count) {
            slot->anim_data = 0;
            slot->archive = 0;
            slot->res_id = STAGE_V4_U16_NONE;
            return 1;
        }
    }
    return 0;
}
