// FUN_020a74e8 - readable. matched: src/arm9/FUN_020a74e8.c
/* Enable or disable the three chat log page buttons according to available entry count. */
#include <psz_ui_v2.h>

void ChatLogPanel_SyncPageButtons(void *panel)
{
    s32 entry_count = ChatHistoryRing_GetCount(TouchMenuMgr_GetState());
    s32 btn_idx;

    for (btn_idx = 0; btn_idx < CHAT_LOG_PAGE_BTN_COUNT; btn_idx++) {
        if (btn_idx < entry_count)
            TouchMenu_ClearBtnMask(panel, btn_idx + CHAT_LOG_PAGE_BTN_BASE, CHAT_LOG_PAGE_BTN_MASK);
        else
            TouchMenu_SetBtnMask(panel, btn_idx + CHAT_LOG_PAGE_BTN_BASE, CHAT_LOG_PAGE_BTN_MASK);
    }
}
