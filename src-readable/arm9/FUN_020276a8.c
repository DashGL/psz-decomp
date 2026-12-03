// FUN_020276a8 - readable. matched: src/arm9/FUN_020276a8.c
/* Worker callback that closes the underlying CPS socket for TCP or SSL sockets. */
#include <psz_nns_arm_v2.h>

s32 SOCLi_CloseCallBack(SoclCmdCloseArg *cmd)
{
    s32 need_cps_close = 1;
    s8 mode = cmd->socket->flag_mode;

    if (mode != SOCL_FLAGMODE_TCP && mode != SOCL_FLAGMODE_SSL)
        need_cps_close = 0;
    if (need_cps_close)
        CPS_SocClose();
    return 0;
}
