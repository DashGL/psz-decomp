// FUN_020bd4ec - readable. matched: src/arm9/FUN_020bd4ec.c
/* Start a Wi-Fi match session: reset closed state, copy UTF-16 nickname, bind callbacks, and launch inet. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 WifiSession_StartConnect(UpperWifiSession *session, u16 *nick_src, void *cb_src, void *user_ctx)
{
    if (session->state == UPPER_WIFI_STATE_CLOSED)
        session->on_reset();
    if (session->state != UPPER_WIFI_STATE_IDLE)
        return 0;
    FriendMgr_PrepareConnect(FriendMgr_GetInstance());
    if (Dwc_CheckUserData(FriendMgr_GetDwcUserData(FriendMgr_GetInstance()))) {
        u16 *nick_dst = session->nick_utf16;
        u16 *nick_end = nick_dst + UPPER_WIFI_NICK_MAX_CHARS;
        while (*nick_src && nick_dst < nick_end) {
            *nick_dst = *nick_src;
            nick_src++;
            nick_dst++;
        }
        *nick_dst = 0;
        WifiSession_BindCallbacks(session->callback_block, cb_src);
        session->user_ctx = user_ctx;
        DwcInet_SetWorkBuf(session->inet_work);
        DwcInet_SetUserCtx(user_ctx);
        DwcInet_StartConnect();
        session->state = UPPER_WIFI_STATE_CONNECTING;
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
