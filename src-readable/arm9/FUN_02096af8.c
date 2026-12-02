// FUN_02096af8 - readable. matched: src/arm9/FUN_02096af8.c
/* Forward a chat message payload and explicit mode to the active field chat owner. */
#include <psz_net_ext.h>

void FieldChatMgr_ForwardWithMode(FieldChatMgrExt *mgr, void *msg_arg, s32 mode)
{
    if (mgr->owner)
        FieldChatOwner_ForwardMsg(mgr->owner, msg_arg, mode);
}
