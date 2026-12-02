// FUN_0209df84 - readable. matched: src/arm9/FUN_0209df84.c
/* Dispatch the singleton TextTableMgr update to its alternate or primary handler based on area mode. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
extern TextTableMgrExt *g_TextTableMgr;
extern StageAreaMgr *g_WorldAreaMgr;

void TextTableMgr_DispatchUpdate(void)
{
    TextTableMgrExt *mgr = g_TextTableMgr;

    if (mgr) {
        if (NET_EXT_IS_ALT_AREA_MODE(g_WorldAreaMgr))
            TextTableMgr_UpdateAlt(mgr);
        else
            TextTableMgr_UpdatePrimary(mgr);
    }
}
}
#endif
