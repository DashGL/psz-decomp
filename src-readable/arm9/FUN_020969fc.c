// FUN_020969fc - readable. matched: src/arm9/FUN_020969fc.c
/* Look up trigger code A from the active owner's primary trigger index, or 0 if detached. */
#include <psz_net_ext.h>

u32 FieldChatMgr_GetTriggerCodeA(FieldChatMgrExt *mgr)
{
    FieldChatOwner *owner = mgr->owner;

    if (owner)
        return FieldChat_GetTriggerCode(owner->trigger_idx_a);
    return 0;
}
