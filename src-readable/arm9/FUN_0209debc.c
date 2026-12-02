// FUN_0209debc - readable. matched: src/arm9/FUN_0209debc.c
/* Lazily allocate and construct the 120-byte singleton TextTableMgr instance. */
#include <psz_net_ext.h>

extern TextTableMgrExt *g_TextTableMgr;

void TextTableMgr_Create(void)
{
    if (!g_TextTableMgr) {
        TextTableMgrExt *mgr = psz_new(TEXT_TABLE_MGR_SIZE);

        if (mgr)
            mgr = TextTableMgr_Ctor(mgr);
        g_TextTableMgr = mgr;
    }
}
