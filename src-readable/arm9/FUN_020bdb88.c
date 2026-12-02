// FUN_020bdb88 - readable. matched: src/arm9/FUN_020bdb88.c
/* Handle DWC matchmaking completion: enter match, revert to ready on cancel, or flag error. */
#include <psz_engine_v4.h>

void DwcSession_OnMatchComplete(
    DwcSession *session, s32 err, u32 cancel, u32 self_close, u32 host_close, u32 arg4, u32 arg5)
{
    if (!err) {
        if (cancel && (self_close == 1 || host_close == 1)) {
            session->state = DWC_STATE_READY;
            return;
        }
        DwcSession_EnterMatch(session);
    } else
        session->error_code = DWC_ERR_MATCH_FAILED;
}
