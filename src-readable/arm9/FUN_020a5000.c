// FUN_020a5000 - readable. matched: src/arm9/FUN_020a5000.c
/* Queue a pending touch menu command and request the menu quest flow state while in field play. */
#include <psz_ui_v3.h>

void TouchMenu_QueueTransition(u32 cmd_id)
{
    if (!g_TouchMenuQueue.locked && TouchMenu_IsSystemReady()) {
        g_TouchMenuQueue.pending_cmd = cmd_id;
        if (GameStateManager_GetInstance()->curr_state == GAME_STATE_FIELD_PLAY)
            QuestSceneFlow_RequestState(QuestSceneFlow_GetInstance(), QUEST_FLOW_MENU_STATE, 1);
    }
}
