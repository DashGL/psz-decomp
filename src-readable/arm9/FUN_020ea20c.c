// FUN_020ea20c - readable. matched: src/arm9/FUN_020ea20c.c
/* Execute a synchronous NVRAM PXI state machine operation (read, write, or status poll). */
#include "psz_arm9_final_d.h"
#pragma opt_propagation off

int FdDwcNvram_ExecuteOp(u32 state, u32 address, u32 count, u32 buffer)
{
    FdVu32 status_cmd[3], write_cmd[4];
    u32 read_w4, read_w3, read_w2, read_w1, read_w0, addr_lo;
    u64 started;
    int sent = 0;

    status_cmd[0] = FD_NVRAM_CMD_STATUS_0 | (FD_PTR_U32(FdNvram_StatusBufDat) >> 24);
    status_cmd[1] = FD_NVRAM_CMD_STATUS_1 | ((FD_PTR_U32(FdNvram_StatusBufDat) >> 8) & 0xffff);
    status_cmd[2] = FD_NVRAM_CMD_STATUS_2 | ((FD_PTR_U32(FdNvram_StatusBufDat) << 8) & 0xff00);
    write_cmd[0] = FD_NVRAM_CMD_WRITE_0 | ((address >> 16) & 0xff);
    addr_lo = FD_NVRAM_CMD_STATUS_1 | (address & 0xffff);
    write_cmd[1] = FD_NVRAM_CMD_WRITE_1 | count;
    write_cmd[2] = FD_NVRAM_CMD_WRITE_2 | (buffer >> 16);
    write_cmd[3] = FD_NVRAM_CMD_WRITE_3 | (buffer & 0xffff);
    read_w0 = FD_NVRAM_CMD_READ_0 | ((address >> 16) & 0xff);
    {
        u32 two = 2;
        read_w1 = (count >> 16) | (two << 16);
    }
    read_w2 = FD_NVRAM_CMD_READ_2 | (count & 0xffff);
    {
        u32 one = 1;
        read_w3 = (one << 18) | (buffer >> 16);
    }
    read_w4 = FD_NVRAM_CMD_READ_4 | (buffer & 0xffff);

    for (;;) {
        if (!sent) {
            FdNvram_IpcStateDat.ack = 0;
            switch (state) {
            case 1:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, read_w0, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, addr_lo, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, read_w1, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, read_w2, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, read_w3, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, read_w4, 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                break;
            case 2:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, FD_NVRAM_CMD_WREN, 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                break;
            case 3:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, write_cmd[0], 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, addr_lo, 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, write_cmd[1], 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, write_cmd[2], 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, write_cmd[3], 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                started = FdOs_GetTick();
                break;
            case 4:
            case 5:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, status_cmd[0], 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, status_cmd[1], 0) < 0)
                    sent = 0;
                else if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, status_cmd[2], 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                break;
            case 6:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, FD_NVRAM_CMD_WRDI, 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                break;
            case 7:
                if (FdPxi_SendWordByFifo(FD_NVRAM_PXI_CHANNEL, FD_NVRAM_CMD_RDP, 0) < 0)
                    sent = 0;
                else
                    sent = 1;
                break;
            }
            continue;
        }
        if (FdNvram_IpcStateDat.ack != 1)
            continue;
        sent = 0;
        if (FdNvram_IpcStateDat.error)
            break;
        switch (state) {
        case 1:
            return 1;
        case 2:
            state = 4;
            break;
        case 3:
            state = 5;
            break;
        case 4:
        case 5:
            FdDc_InvalidateRange(FdNvram_StatusBufDat, 1);
            if (state == 4) {
                if (FD_NVRAM_STATUS_BYTE & 2) {
                    state = 3;
                    break;
                }
                return 0;
            }
            {
                u8 val = FD_NVRAM_STATUS_BYTE;
                if (!(val & 1))
                    return 1;
                if ((val & 32) || FD_RT_LL_MUL(FdOs_GetTick() - started, 64) / 33514ULL > 4000) {
                    state = 6;
                    break;
                }
                FD_SVC_WAIT_BY_LOOP(FD_NVRAM_SPIN_DELAY);
            }
            break;
        case 6:
            return 0;
        case 7:
            return 1;
        }
    }
    return 0;
}
