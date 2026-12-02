// FUN_02090b54 - readable. matched: src/arm9/FUN_02090b54.c
/* Submit a HUD sprite descriptor using the slot ID resolved from a SubHudSlotTable. */
#include <psz_msg_ui.h>

void SubHudSlot_SubmitSprite(SubHudSlotTable *table, SubHudSpriteDesc *desc, int slot_idx)
{
    SubHudSprite_Submit(desc, SubHudSlot_GetId(table, slot_idx));
}
