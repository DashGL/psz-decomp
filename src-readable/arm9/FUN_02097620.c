// FUN_02097620 - readable. matched: src/arm9/FUN_02097620.c
/* Reset the NPC action request and default chat tag when the owner reports a stale action state. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_ResetIfStale(NpcActionCtrl *ctrl)
{
    if (NpcOwner_IsActionStale(ctrl->owner_ref, 1)) {
        NpcActionRequest_Reset(&ctrl->request);
        NpcChatTag_Copy(ctrl->chat_tag, g_NpcDefaultChatTag);
        return 0;
    }
    return 1;
}
