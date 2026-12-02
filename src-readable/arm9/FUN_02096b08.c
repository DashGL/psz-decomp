// FUN_02096b08 - readable. matched: src/arm9/FUN_02096b08.c
/* Forward a chat message payload to the active field chat owner with default mode 2. */
#include <psz_net_ext.h>

void FieldChatMgr_ForwardDefault(FieldChatMgrExt *mgr, void *msg_arg)
{
    if (mgr->owner)
        FieldChatOwner_ForwardMsg(mgr->owner, msg_arg, FIELD_CHAT_DEFAULT_MODE);
}
