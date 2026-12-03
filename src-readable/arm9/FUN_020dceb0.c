// FUN_020dceb0 - readable. matched: src/arm9/FUN_020dceb0.c
/* Drive the Nintendo Zone beacon discovery state machine, selecting the strongest valid hotspot record after a 3-second scan. */
#include "psz_arm9_final_d.h"

int FdZone_DiscoverTick(void)
{
    int status, idx;
    u32 strongest;

    if (!FdZone_DiscMgrDat.workspace || !FdZone_DiscMgrDat.state)
        return 3;
    status = 1;
    switch (FdZone_DiscMgrDat.phase) {
    case 0:
        FdZone_DiscMgrDat.phase = 1;
        if (FdZone_WmInit(FdZone_DiscMgrDat.workspace, FdZone_CbInitDone, 0))
            FdZone_DiscMgrDat.phase = 11;
        break;
    case 2:
        FdZone_DiscMgrDat.phase = 3;
        if (!FdZone_WmStartScan(FdZone_CbScanDone)) {
            if (FdZone_DiscMgrDat.state->start_tick == 0)
                FdZone_DiscMgrDat.state->start_tick = FdOs_GetTick();
        } else
            FdZone_DiscMgrDat.phase = 10;
        break;
    case 4:
        if (((FdOs_GetTick() - FdZone_DiscMgrDat.state->start_tick) << 6) / 0x82ea < 3000)
            FdZone_DiscMgrDat.phase = 2;
        else
            FdZone_DiscMgrDat.phase = 5;
        break;
    case 5:
        FdZone_DiscMgrDat.phase = 6;
        if (FdZone_WmEndScan(FdZone_CbEndScanDone))
            FdZone_DiscMgrDat.phase = 10;
        break;
    case 7:
        if (FdZone_GetRecords(FdZone_DiscMgrDat.state->rec))
            FdZone_DiscMgrDat.phase = 10;
        idx = 0;
        FdZone_DiscMgrDat.state->best_idx = -1;
        strongest = 0;
        for (; idx < 16; ++idx) {
            if (FdZone_DiscMgrDat.state->rec[idx].valid &&
                (FdZone_DiscMgrDat.state->rec[idx].flags & 2) &&
                FdZone_DiscMgrDat.state->rec[idx].tier <= 3 &&
                FdZone_IsRecordValid(FdZone_DiscMgrDat.state->rec[idx].info)) {
                if (FdZone_DiscMgrDat.state->rec[idx].signal >= strongest) {
                    FdZone_DiscMgrDat.state->best_idx = idx;
                    strongest = FdZone_DiscMgrDat.state->rec[idx].signal;
                }
            }
        }
        FdZone_DiscMgrDat.phase = 8;
        if (FdZone_WmEnd(FdZone_CbEndOkDone))
            FdZone_DiscMgrDat.phase = 11;
        break;
    case 9:
        if (FdZone_DiscMgrDat.state->best_idx >= 0) {
            MI_CpuCopy8(FdZone_DiscMgrDat.state->rec[FdZone_DiscMgrDat.state->best_idx].name1, FdZone_DiscMgrDat.state->dst->name1, 32);
            MI_CpuCopy8(FdZone_DiscMgrDat.state->rec[FdZone_DiscMgrDat.state->best_idx].name2, FdZone_DiscMgrDat.state->dst->name2, 32);
            FdZone_DiscMgrDat.state->dst->tier = FdZone_DiscMgrDat.state->rec[FdZone_DiscMgrDat.state->best_idx].tier;
            MI_CpuCopy8(FdZone_DiscMgrDat.state->rec[FdZone_DiscMgrDat.state->best_idx].info, FdZone_DiscMgrDat.state->dst->info, 10);
            status = 2;
        } else
            FdZone_DiscMgrDat.phase = 11;
        break;
    case 10:
        FdZone_DiscMgrDat.phase = 8;
        if (FdZone_WmEnd(FdZone_CbEndErrDone))
            FdZone_DiscMgrDat.phase = 11;
        break;
    case 11:
        status = 3;
        break;
    }
    return status;
}
