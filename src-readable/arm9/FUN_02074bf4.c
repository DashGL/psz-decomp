// FUN_02074bf4 - readable. matched: src/arm9/FUN_02074bf4.c
/* Tick the local-wireless transport subobject, update peer presence, and dispatch phase handler. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void NetLocalCtrl_Update(NetLocalCtrl *ctrl)
{
    if (ctrl->transport) {
        ctrl->transport->tick();
        ctrl->last_status = ctrl->transport->get_status();
        NetPresence_UpdatePeers();
        switch (ctrl->phase) {
        case 0:
            NetLocal_UpdatePhase0(ctrl);
            break;
        case 1:
            NetLocal_UpdatePhase1(ctrl);
            break;
        case 2:
            NetLocal_UpdatePhase2(ctrl);
            break;
        case 3:
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
