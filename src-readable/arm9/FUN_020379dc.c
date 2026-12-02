// FUN_020379dc - readable. matched: src/arm9/FUN_020379dc.c
/* Construct an empty resource animation slot with its vtable and invalid ID sentinels. */
#include <psz_stage_v4.h>

ResAnimSlotV4 *ResAnimSlot_Ctor(ResAnimSlotV4 *slot)
{
    STAGE_V4_ASSIGN_VTABLE(slot->vtable, g_ResAnimSlotVtableV4);
    slot->res_id = STAGE_V4_U16_NONE;
    slot->archive = 0;
    slot->anim_data = 0;
    slot->ref_count = 0;
    slot->sub_index = STAGE_V4_U8_NONE;
    slot->kind = STAGE_V4_U8_NONE;
    slot->state_flag = 0;
    return slot;
}
