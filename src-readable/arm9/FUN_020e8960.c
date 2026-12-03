// FUN_020e8960 - readable. matched: src/arm9/FUN_020e8960.c
/* Map a QR2 error code to a DWC error code based on the active DWC state. */
#include "psz_upper_v6.h"

s32 DwcMatch_HandleQr2Error(s32 qr2_err)
{
    s32 err_type;
    s32 err_offset;
    if (qr2_err == 0)
        return 0;
    switch (qr2_err) {
    case 1:
        err_type = DWC_ERROR_NETWORK;
        err_offset = err_type - 0x38;
        break;
    case 2:
        err_type = DWC_ERROR_NETWORK;
        err_offset = err_type - 0x42;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_offset = err_type - 0x24;
        break;
    case 4:
        err_type = DWC_ERROR_NETWORK;
        err_offset = err_type - 0x56;
        break;
    case 5:
        err_type = DWC_ERROR_NETWORK;
        err_offset = err_type - 0x1a;
        break;
    }
    switch (Upper6_DwcMain_GetState()) {
    case DWC_STATE_ONLINE:
        Upper6_DwcLogin_HandleError(err_type, err_offset - DWC_ECODE_QR2_LOGIN_BASE);
        break;
    case DWC_STATE_UPDATE_SERVERS:
        DwcFriend_HandleError(err_type, err_offset - DWC_ECODE_QR2_FRIEND_BASE);
        break;
    case DWC_STATE_MATCHING:
        DwcMatch_HandleError(err_type, err_offset - DWC_ECODE_QR2_MATCH_BASE);
        break;
    default:
        Upper6_DwcError_Set(err_type, err_offset - DWC_ECODE_QR2_OTHER_BASE);
        break;
    }
    return qr2_err;
}
