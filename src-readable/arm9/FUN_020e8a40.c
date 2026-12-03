// FUN_020e8a40 - readable. matched: src/arm9/FUN_020e8a40.c
/* Report a matchmaking network error for unrecognized command status codes. */
#include "psz_upper_v6.h"
#pragma opt_propagation off

s32 DwcMatch_HandleCommandError(s32 status_code)
{
    s32 err_type;
    if (status_code == 0)
        return 0;
    switch (status_code) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    err_type = DWC_ERROR_NETWORK;
    if (err_type)
        DwcMatch_HandleError(err_type, DWC_ECODE_MATCH_CMD_FATAL);
    return status_code;
}
