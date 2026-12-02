// FUN_02096c64 - readable. matched: src/arm9/FUN_02096c64.c
/* Reset an NPC action request record to inactive with default tag and cleared parameters. */
#include <psz_ui_v4.h>

void NpcActionRequest_Reset(NpcActionRequest *req)
{
    req->active = 0;
    NpcChatTag_Copy(&req->action_idx, g_NpcDefaultChatTag);
    req->arg_a = NPC_TARGET_NONE;
    req->arg_b = 0;
}
