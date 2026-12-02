// FUN_0208f074 - readable. matched: src/arm9/FUN_0208f074.c
/* Destroy all loaded message banks and free the global MsgMgr singleton. */
#include <psz_msg_ui.h>

void MsgMgr_Destroy(void)
{
    MsgMgr *mgr = g_MsgMgr;

    if (mgr) {
        if (mgr) {
            if (mgr) {
                MsgMgr_DestroyBanks(mgr);
                psz_delete(mgr);
            }
            g_MsgMgr = 0;
        }
    }
}
