// FUN_020e88f8 - readable. matched: src/arm9/FUN_020e88f8.c
/* Map a ServerBrowser error code to a DWC matchmaking error and dispatch it. */
#include "psz_upper_v6.h"

u32 DwcMatch_HandleSbError(u32 sb_err, u32 err_detail)
{
    u32 err_type = sb_err;
    if (!err_type)
        return 0;
    switch (sb_err) {
    case 1:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG50;
        break;
    case 2:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG30;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG20;
        break;
    case 4:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG40;
        break;
    case 5:
        err_type = DWC_ERROR_FATAL;
        err_detail = DWC_GP_DETAIL_NEG1;
        break;
    case 6:
        err_type = DWC_ERROR_FATAL;
        err_detail = DWC_GP_DETAIL_NEG2;
        break;
    }
    DwcMatch_HandleError(err_type, err_detail - DWC_ECODE_MATCH_SB_BASE);
    return sb_err;
}
