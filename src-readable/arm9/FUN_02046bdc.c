// FUN_02046bdc - readable. matched: src/arm9/FUN_02046bdc.c
/* Store the playback speed word at +0x24 of an effect animation slot controller. */
#include <psz_stage_ext.h>

void FxAnimSlot_SetSpeed(FxAnimSlotCtrl *anim_slot, s32 speed_val)
{
    anim_slot->speed = speed_val;
}
