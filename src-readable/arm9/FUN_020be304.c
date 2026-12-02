// FUN_020be304 - readable. matched: src/arm9/FUN_020be304.c
/* Poll DWC for pending errors, execute the corresponding recovery action, and notify callback. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void DwcSession_PollError(DwcSessionErrCpp *session)
{
    if (session->state == DWC_STATE_FATAL)
        return;
    s32 err_res = DwcLib_GetErrorDetail(&session->err_code, &session->err_type);
    session->err_result = err_res;
    if (!err_res)
        return;
    DwcLib_ClearError();
    switch (session->err_type) {
    case DWC_ERR_ACT_CLOSE:
        DwcLib_ShutdownFriendsMatch();
        break;
    case DWC_ERR_ACT_RESET:
        DwcLib_ShutdownFriendsMatch();
        session->DisconnectSelf();
        break;
    case DWC_ERR_ACT_FATAL:
        session->state = DWC_STATE_FATAL;
        break;
    case DWC_ERR_ACT_DISCONNECT:
    case DWC_ERR_ACT_RECONNECT:
        DwcSession_RecoverError(session);
        break;
    }
    if (session->err_callback)
        session->err_callback(session->err_code, session->err_type);
}

#ifdef __cplusplus
}
#endif
