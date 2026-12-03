// FUN_0206455c - readable. matched: src/arm9/FUN_0206455c.c
/* Forward unexpected Wireless Manager error codes to the Multiboot state callback as ERROR (255). */
#include "psz_nitro_arm_v3.h"

void MBi_ReportWmError(s32 api_id, s32 err_code)
{
    u16 err_payload[2];
    if (err_code == WM_ERRCODE_OPERATING || err_code == WM_ERRCODE_SUCCESS)
        return;
    err_payload[0] = api_id;
    err_payload[1] = err_code;
    MB_COMM_INVOKE_CB(MB_COMM_PSTATE_ERROR, err_payload);
}
