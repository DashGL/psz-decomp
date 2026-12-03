// FUN_020e088c - readable. matched: src/arm9/FUN_020e088c.c
/* Advance the DWC internet connection state machine, polling Auto-Connect and falling back to Nintendo Zone discovery. */
#include "psz_arm9_final_d.h"

#pragma opt_propagation off

int FdDwcInet_Process(void)
{
    FdDwcInetWork *work = FdDwcInet_GlobalDat.work;
    int ac_state;

    if (!work)
        return 0;
    switch (work->zone_phase) {
    case 1:
        return 2;
    case 2:
        return 2;
    case 3:
        FdDwcInet_EndZone();
        FdDwcErr_Set(5, FdDwcInet_GlobalDat.last_err);
        FdDwcInet_GlobalDat.work->state = 7;
        FdDwcInet_GlobalDat.work->zone_phase = 4;
        return 7;
    case 4:
        return 7;
    case 0:
    default:
        if (work->state == 1)
            return work->state;
        ac_state = FdDwcAc_GetState();
        if (ac_state == 5) {
            FdDwcInet_GlobalDat.work->state = 4;
            FdDwcInet_GlobalDat.work->connected_flag = 1;
            FdDwcInet_GlobalDat.work->tried_zone = 1;
            return 4;
        }
        if (ac_state < 0) {
            if (ac_state >= -10) {
                FdDwcErr_Set(9, -50199);
                FdDwcInet_GlobalDat.work->state = 8;
                return 8;
            }
            work = FdDwcInet_GlobalDat.work;
            if (work->tried_zone == 0) {
                u16 port_cfg = work->port_cfg;
                int link_lvl = FdNet_GetLinkLevel();
                FdDwcInet_GlobalDat.last_err = ac_state;
                FdDwcInet_StopAc();
                FdDwcInet_InitZone(work, port_cfg, 1, FD_AS_U16(link_lvl));
                FdZone_StartDiscover(FdDwcInet_GlobalDat.work->zone_buf);
                {
                    int next_state;
                    FdDwcInet_GlobalDat.work->zone_phase = 1;
                    next_state = 2;
                    FdDwcInet_GlobalDat.work->retry_count = 0;
                    return next_state;
                }
            }
            if (FdDwcInet_GlobalDat.last_err < ac_state)
                ac_state = FdDwcInet_GlobalDat.last_err;
            FdDwcErr_Set(5, ac_state);
            FdDwcInet_GlobalDat.work->state = 7;
            return 7;
        }
        return 2;
    }
}
