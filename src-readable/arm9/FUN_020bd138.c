// FUN_020bd138 - readable. matched: src/arm9/FUN_020bd138.c
/* Deleting destructor for a DWC Wi-Fi session object. */
#include <psz_engine_v5.h>

DwcSession *DwcSession_Delete(DwcSession *session)
{
    session->vtbl = ENG5_VTBL_ADDR(g_DwcSessionVtbl);
    FriendMgr_ClearCache();
    DwcSession_CloseAll(session);
    if (session->friend_entries) {
        psz_free_checked(session->friend_entries);
        session->friend_entries = 0;
    }
    if (session->sub_obj) {
        ENG5_SAFE_DESTROY_V1(session->sub_obj);
        session->sub_obj = 0;
    }
    g_DwcSessionState.active_session = 0;
    NetBase_Dtor(session);
    psz_delete(session);
    return session;
}
