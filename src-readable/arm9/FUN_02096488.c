// FUN_02096488 - readable. matched: src/arm9/FUN_02096488.c
/* Return the singleton FieldChatMgr instance, creating it lazily if needed. */
#include <psz_net_ext.h>

extern FieldChatMgrExt *g_FieldChatMgr;

FieldChatMgrExt *FieldChatMgr_GetInstance(void)
{
    if (!g_FieldChatMgr)
        FieldChatMgr_Create();
    return g_FieldChatMgr;
}
