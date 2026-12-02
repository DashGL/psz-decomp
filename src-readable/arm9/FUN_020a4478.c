// FUN_020a4478 - readable. matched: src/arm9/FUN_020a4478.c
/* Construct a visual-chat panel, zero its four cells and slots, and reset its UI layout. */
#include <psz_ui_v5.h>

VisualChatPanel *VisualChatPanel_Ctor(VisualChatPanel *panel)
{
    VisualChatCell *cell;
    VisualChatSlot *slot;
    s32 slot_idx;

    UiPanelBase_Ctor(panel);
    panel->state_a = 0;
    panel->state_b = 0;
    Ui_MemZero(panel->entries_a, VISUAL_CHAT_ARRAY_BYTES);
    Ui_MemZero(panel->entries_b, VISUAL_CHAT_ARRAY_BYTES);
    cell = panel->cells;
    do {
        cell->flag_a = 0;
        cell->flag_b = 0;
        cell++;
    } while (cell < &panel->cells[VISUAL_CHAT_SLOT_COUNT]);
    slot = panel->slots;
    do {
        VisualChatSlot_Init(slot);
        slot++;
    } while (slot < &panel->slots[VISUAL_CHAT_SLOT_COUNT]);
    for (slot_idx = 0; slot_idx < VISUAL_CHAT_SLOT_COUNT; slot_idx++) {
        panel->entries_b[slot_idx] = 0;
        panel->entries_a[slot_idx] = 0;
    }
    VisualChatPanel_ResetLayout(panel);
    return panel;
}
