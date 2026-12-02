// FUN_020a4454 - readable. matched: src/arm9/FUN_020a4454.c
/* Clear a visual-chat slot record and initialize its default off-screen anchor coordinates. */
#include <psz_ui_v5.h>

VisualChatSlot *VisualChatSlot_Init(VisualChatSlot *slot)
{
    Ui_MemZero(slot, VISUAL_CHAT_SLOT_BYTES);
    Ui_CpuClearFast(slot, VISUAL_CHAT_SLOT_BYTES);
    slot->x_pos = VISUAL_CHAT_SLOT_INIT_X;
    slot->y_pos = VISUAL_CHAT_SLOT_INIT_Y;
    return slot;
}
