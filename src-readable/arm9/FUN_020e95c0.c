// FUN_020e95c0 - readable. matched: src/arm9/FUN_020e95c0.c
/* Increment QR2 retry count on failure and signal a matchmaking error at limit 5. */
#include "psz_upper_v6.h"

s32 DwcMatch_CheckQr2RetryLimit(s32 succeeded)
{
    if (succeeded)
        return 1;
    if (Upper6_DwcMatch_GetCtrl()->match_type != DWC_MATCH_TYPE_FRIENDS_CLIENT)
        Upper6_DwcMatch_GetCtrl()->qr2_retry_count++;
    if (Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_CLIENT
        || Upper6_DwcMatch_GetCtrl()->qr2_retry_count >= DWC_MATCH_QR2_RETRY_LIMIT) {
        DwcMatch_HandleError(DWC_ERROR_NETWORK, DWC_ECODE_MATCH_QR2_RETRY);
        return 0;
    }
    return 1;
}
