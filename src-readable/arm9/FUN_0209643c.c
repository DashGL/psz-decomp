// FUN_0209643c - readable. matched: src/arm9/FUN_0209643c.c
/* Lazily allocate and initialize the 48-byte singleton FieldChatMgr instance. */
#include <psz_net_ext.h>

extern FieldChatMgrExt *g_FieldChatMgr;

void FieldChatMgr_Create(void)
{
    if (!g_FieldChatMgr) {
        FieldChatMgrExt *mgr = psz_new(FIELD_CHAT_MGR_SIZE);

        if (mgr)
            mgr = FieldChatMgr_Init(mgr);
        g_FieldChatMgr = mgr;
    }
}
