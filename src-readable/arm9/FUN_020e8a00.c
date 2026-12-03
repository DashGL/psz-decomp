// FUN_020e8a00 - readable. matched: src/arm9/FUN_020e8a00.c
/* Map a NAT negotiation error code to a DWC matchmaking error and dispatch it. */
#include "psz_upper_v6.h"

s32 DwcMatch_HandleNatNegError(s32 nn_err)
{
    s32 err_type;
    s32 err_offset;
    if (nn_err == 0)
        return 0;
    switch (nn_err) {
    case 1:
        err_type = DWC_ERROR_FATAL;
        err_offset = -1;
        break;
    case 2:
        err_type = DWC_ERROR_NETWORK;
        err_offset = -50;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_offset = -30;
        break;
    }
    DwcMatch_HandleError(err_type, err_offset - DWC_ECODE_MATCH_NN_BASE);
    return nn_err;
}
