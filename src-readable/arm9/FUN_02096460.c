// FUN_02096460 - readable. matched: src/arm9/FUN_02096460.c
/* Destroy and free the singleton FieldChatMgr instance and clear its global pointer. */
#include <psz_net_ext.h>

extern FieldChatMgrExt *g_FieldChatMgr;

void FieldChatMgr_Destroy(void)
{
    FieldChatMgrExt *mgr = g_FieldChatMgr;

    if (mgr) {
        if (mgr) {
            if (mgr) {
                FieldChatMgr_Dtor(mgr);
                psz_delete(mgr);
            }
            g_FieldChatMgr = 0;
        }
    }
}
