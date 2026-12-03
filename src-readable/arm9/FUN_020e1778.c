// FUN_020e1778 - readable. matched: src/arm9/FUN_020e1778.c
/* Map a GP error code using the active DWC main state and dispatch to handlers. */
#include "psz_upper_v6.h"

s32 DwcMain_HandleGpError(s32 gp_err)
{
    s32 err_type;
    s32 err_code;
    if (gp_err == 0)
        return 0;
    switch (gp_err) {
    case 1:
        err_type = DWC_ERROR_FATAL;
        err_code = err_type - 10;
        break;
    case 2:
        err_type = DWC_ERROR_FATAL;
        err_code = err_type - 11;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_code = err_type - 16;
        break;
    case 4:
        err_type = DWC_ERROR_NETWORK;
        err_code = err_type - 26;
        break;
    }
    switch (g_DwcMainWork->state) {
    case DWC_STATE_CONNECTING:
        err_code -= DWC_ECODE_LOGIN_GP_BASE;
        Upper6_DwcLogin_HandleError(err_type, err_code);
        break;
    case DWC_STATE_ONLINE:
        err_code -= DWC_ECODE_LOGIN_GP_BASE;
        if (g_DwcMainWork->login_retry_count < 1)
            Upper6_DwcLogin_HandleError(err_type, err_code);
        break;
    case DWC_STATE_MATCHING:
        err_code -= DWC_ECODE_MATCH_GP_BASE;
        DwcMatch_HandleError(err_type, err_code);
        break;
    case DWC_STATE_UPDATE_SERVERS:
        err_code -= DWC_ECODE_FRIEND_GP_BASE;
        break;
    default:
        err_code -= DWC_ECODE_GP_OTHER_BASE;
        break;
    }
    DwcFriend_HandleError(err_type, err_code);
    return gp_err;
}
