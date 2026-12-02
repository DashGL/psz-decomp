// FUN_0208bbc0 - readable. matched: src/arm9/FUN_0208bbc0.c
/* Look up a localized string from the message table and render it into the primary or secondary label. */
#include <psz_ui_v4.h>

void ItemInfoWin_DrawLocalizedText(ItemInfoWin *win, s32 group_id, s32 entry_id, s32 pos_x, s32 pos_y, s32 use_secondary)
{
    void *msg_mgr = MsgTableMgr_GetInstance();
    s32 active_slot = TextTableMgr_GetActiveSlot(TextTableMgr_GetInstance());

    if (msg_mgr) {
        if (use_secondary)
            UiLabel_DrawText(win->secondary_label, MsgTable_GetEntry(msg_mgr, active_slot, group_id, entry_id), pos_x, pos_y, SUB_HUD_TEXT_ALIGN_MODE);
        else
            UiLabel_DrawText(win->primary_label, MsgTable_GetEntry(msg_mgr, active_slot, group_id, entry_id), pos_x, pos_y, SUB_HUD_TEXT_ALIGN_MODE);
    }
}
