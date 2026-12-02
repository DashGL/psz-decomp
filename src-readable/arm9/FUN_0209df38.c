// FUN_0209df38 - readable. matched: src/arm9/FUN_0209df38.c
/* Destroy and free the singleton TextTableMgr instance and clear its global pointer. */
#include <psz_net_ext.h>

extern TextTableMgrExt *g_TextTableMgr;

void TextTableMgr_Destroy(void)
{
    TextTableMgrExt *mgr = g_TextTableMgr;

    if (mgr) {
        if (mgr) {
            TextTableMgr_Dtor(mgr);
            psz_delete(mgr);
        }
        g_TextTableMgr = 0;
    }
}
