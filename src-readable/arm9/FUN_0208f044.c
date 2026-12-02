// FUN_0208f044 - readable. matched: src/arm9/FUN_0208f044.c
/* Lazily allocate and construct the global MsgMgr singleton. */
#include <psz_msg_ui.h>

void MsgMgr_Create(void)
{
    if (!g_MsgMgr) {
        MsgMgr *mgr = psz_new(sizeof(MsgMgr));

        if (mgr)
            mgr = MsgMgr_Ctor(mgr);
        g_MsgMgr = mgr;
    }
}
