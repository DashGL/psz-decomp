// FUN_02096a10 - readable. matched: src/arm9/FUN_02096a10.c
/* Look up trigger code B from the active owner's secondary trigger index, or default 5 if detached. */
#include <psz_net_ext.h>

u32 FieldChatMgr_GetTriggerCodeB(FieldChatMgrExt *mgr)
{
    FieldChatOwner *owner = mgr->owner;

    if (owner)
        return FieldChat_GetTriggerCode(owner->trigger_idx_b);
    return FIELD_CHAT_DEFAULT_TRIGGER_B;
}
