// FUN_020a5fb4 - readable. matched: src/arm9/FUN_020a5fb4.c
/* Switch the visual-chat touch menu to the page corresponding to the selected tab index. */
#include <psz_ui_v2.h>

void VisualChatMenu_SwitchTab(void *menu, s32 tab_idx)
{
    switch (tab_idx) {
    case 0:
        break;
    case 1:
        VisualChatMenu_SetPage(menu, VCHAT_TAB_PRESET_PAGE);
        return;
    case 2:
        VisualChatMenu_SetPage(menu, VCHAT_TAB_DRAW_PAGE);
        return;
    default:
        break;
    }
    VisualChatMenu_SetPage(menu, VCHAT_TAB_DEFAULT_PAGE);
}
