// FUN_02098030 - readable. matched: src/arm9/FUN_02098030.c
/* Post a message identifier to the NPC chat box and arm the 30-frame display timer. */
#include <psz_world_fx.h>

void NpcChatBox_PostMessage(NpcChatBox *chat_box, u32 msg_id)
{
    chat_box->msg_id = msg_id;
    chat_box->display_timer = NPC_CHAT_DISPLAY_FRAMES;
}
