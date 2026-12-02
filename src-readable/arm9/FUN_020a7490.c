// FUN_020a7490 - readable. matched: src/arm9/FUN_020a7490.c
/* Allocate a chat log transition operation based on pending chat count and update status text. */
#include <psz_ui_v3.h>

void ChatLogPanel_StartTransition(ChatLogPanelObj *panel, s32 action_arg)
{
    s32 req_kind;
    void *transition;

    if (FieldChatMgr_CountPending(FieldChatMgr_GetInstance()) > 0)
        req_kind = CHAT_LOG_TRANSITION_KIND_BUSY;
    else
        req_kind = CHAT_LOG_TRANSITION_KIND_IDLE;
    transition = psz_alloc_zero(CHAT_LOG_TRANSITION_BYTES);
    if (transition)
        ChatTransition_Init(transition, req_kind, panel->owner->target_id, action_arg, g_ChatTransitionParam, 0);
    panel->panel_state = CHAT_LOG_TRANSITION_STATE;
    ChatLogPanel_SetStatusText(panel, CHAT_LOG_TRANSITION_MSG_IDX);
}
