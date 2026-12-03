// FUN_02052b90 - readable. matched: src/arm9/FUN_02052b90.c
/* Initialize the ARM9 Wireless Manager work buffer, port tables, command message queue, and PXI receive hook. */
#include "psz_arm_tail_v1.h"
#pragma opt_common_subs off

int WMi_Init(At1WmArm9Buf *buffer, u16 dma_no, u32 size)
{
    u32 irq_state = AT1_OS_DisableInterrupts();

    if (g_WmGlobalWork.initialized) {
        AT1_OS_RestoreInterrupts(irq_state);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (!buffer) {
        AT1_OS_RestoreInterrupts(irq_state);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (dma_no > 3) {
        AT1_OS_RestoreInterrupts(irq_state);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (AT1_U32(buffer) & 0x1f) {
        AT1_OS_RestoreInterrupts(irq_state);
        return WM_ERRCODE_INVALID_PARAM;
    }
    OS_WaitVBlankIntrOrInit();
    if (!PXI_IsCallbackReady(AT1_WM_PXI_TAG, 1)) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 4;
    }
    DC_InvalidateRange(buffer, size);
    MI_DmaFill32(dma_no, buffer, 0, size);
    g_WmGlobalWork.buf = buffer;
    buffer->status = AT1_U8_PTR(buffer) + AT1_WM_BUF_STATUS_OFF;
    g_WmGlobalWork.buf->fifo7to9 = g_WmGlobalWork.buf->status + AT1_WM_BUF_FIFO7_OFF;
    g_WmGlobalWork.buf->my_mac_or_buf = g_WmGlobalWork.buf->fifo7to9 + AT1_WM_BUF_MAC_OFF;
    g_WmGlobalWork.buf->port_buf = g_WmGlobalWork.buf->my_mac_or_buf + AT1_WM_BUF_PORT_OFF;
    WMi_InitFifoStatus();
    g_WmGlobalWork.buf->dma_no = dma_no;
    g_WmGlobalWork.buf->ind_cb = 0;
    g_WmGlobalWork.buf->ind_flag = 0;
    {
        int port_idx;
        for (port_idx = 0; port_idx < 16; port_idx++) {
            g_WmGlobalWork.buf->port_cb_table[port_idx] = 0;
            g_WmGlobalWork.buf->port_arg_table[port_idx] = 0;
        }
    }
    OS_InitMessageQueue(g_WmCmdMsgQueue, g_WmCmdMsgBuf, 10);
    {
        int slot_idx;
        for (slot_idx = 0; slot_idx < 10; slot_idx++) {
            *AT1_U16_PTR(g_WmCmdBufPool[slot_idx]) = 0x8000;
            DC_StoreRange(g_WmCmdBufPool[slot_idx], 2);
            OS_SendMessage(g_WmCmdMsgQueue, g_WmCmdBufPool[slot_idx], 1);
        }
    }
    PXI_SetFifoRecvCallback(AT1_WM_PXI_TAG, AT1_FN_PTR(WMi_ReceiveFifoCallback));
    g_WmGlobalWork.initialized = 1;
    AT1_OS_RestoreInterrupts(irq_state);
    return WM_ERRCODE_SUCCESS;
}
