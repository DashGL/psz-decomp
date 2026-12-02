// FUN_0209e000 - readable. matched: src/arm9/FUN_0209e000.c
/* Release both primary and secondary owned resources on the singleton TextTableMgr if present. */
#include <psz_net_ext.h>

extern TextTableMgrExt *g_TextTableMgr;

void TextTableMgr_ReleaseAll(void)
{
    TextTableMgrExt *mgr = g_TextTableMgr;

    if (mgr) {
        TextTableMgr_ReleasePrimary(mgr);
        TextTableMgr_ReleaseSecondary(g_TextTableMgr);
    }
}
