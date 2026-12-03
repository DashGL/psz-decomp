// FUN_02053078 - readable. matched: src/arm9/FUN_02053078.c
/* Handle incoming ARM7->ARM9 Wireless Manager PXI FIFO messages, dispatch callbacks, and update peer AID state. */
#include "psz_arm9_final_b.h"

void WM_OnFifoRecv(void *tag, u8 *message, int has_error)
{
    FbWmState *state = FB_WM_STATE_PTR();
    u16 msg_type;

    if (has_error)
        return;

    FbDC_InvalidateRange(state->fifo7to9, 0x100);
    if (!state->pwr_mgt_mode)
        FbDC_InvalidateRange(state->status, 0x800);
    if (message != FB_U8_PTR(state->fifo7to9))
        FbDC_InvalidateRange(message, 0x100);

    msg_type = FB_U16_AT(message, 0);
    if (msg_type >= 44) {
        if (msg_type == 128) {
            if (FB_U16_AT(message, 2) == 19)
                FbOs_Terminate();
            if (state->ind_cb)
                state->ind_cb(message);
        } else if (msg_type == 130) {
            u16 port = FB_U16_AT(message, 6);

            if (state->port_cb[port]) {
                FB_U32_AT(message, 0x1c) = FB_U32(state->port_cb_arg[port]);
                FB_U16_AT(message, 0x22) = FB_U16(state->connected_aid_bitmap);
                FbDC_InvalidateRange(FB_PTR(FB_U32_AT(message, 8)), FB_U16_AT(state->status, 0x72));
                state->port_cb[FB_U16_AT(message, 6)](message);
            }
        } else if (msg_type == 129) {
            FB_U16_AT(message, 0) = 15;
            if (FB_U32_AT(message, 0x1c))
                FB_WM_CALL_CB(FB_U32_AT(message, 0x1c), message);
        }
    } else {
        FbWmCallbackFn callback;

        if (msg_type == 14 && (FB_U16_AT(message, 4) == 11 || FB_U16_AT(message, 4) == 12) && !FB_U16_AT(message, 2))
            FbDC_InvalidateRange(FB_PTR(FB_U32_AT(message, 8)), FB_U16_AT(state->status, 0x72));

        msg_type = FB_U16_AT(message, 0);
        if (msg_type == 2 && !FB_U16_AT(message, 2)) {
            callback = state->cb_table[msg_type];
            FbWm_FinishEnd();
            if (callback)
                callback(message);
            return;
        }

        if (state->cb_table[msg_type]) {
            state->cb_table[msg_type](message);
            if (!FB_U16_AT(g_FbWmWorkBuf, 0))
                return;
        }

        msg_type = FB_U16_AT(message, 0);
        if (msg_type == 8 || msg_type == 12) {
            u16 event, peer_aid, my_role, extra;
            u8 *mac_addr, *payload;
            u16 max_send, max_recv;

            if (msg_type == 8) {
                mac_addr = message + 10;
                event = FB_U16_AT(message, 8);
                peer_aid = FB_U16_AT(message, 16);
                extra = FB_U16_AT(message, 18);
                payload = message + 20;
                my_role = 0;
                max_send = FB_U16_AT(message, 44);
                max_recv = FB_U16_AT(message, 46);
            } else if (msg_type == 12) {
                event = FB_U16_AT(message, 8);
                my_role = FB_U16_AT(message, 10);
                extra = FB_U16_AT(message, 12);
                peer_aid = 0;
                payload = 0;
                mac_addr = message + 16;
                max_send = FB_U16_AT(message, 22);
                max_recv = FB_U16_AT(message, 24);
            }

            if (event == 7 || event == 9 || event == 26) {
                u16 port_idx;

                if (event == 7)
                    state->connected_aid_bitmap |= (1 << peer_aid);
                else
                    state->connected_aid_bitmap &= ~(1 << peer_aid);
                state->my_aid = my_role;

                FbMi_CpuFill8(g_FbWmPortEventBuf, 0, 68);
                FB_U16_AT(g_FbWmWorkBuf, 0x50) = 130;
                FB_U16_AT(g_FbWmWorkBuf, 0x52) = 0;
                FB_U16_AT(g_FbWmWorkBuf, 0x54) = event;
                FB_U32_AT(g_FbWmWorkBuf, 0x58) = 0;
                FB_U32_AT(g_FbWmWorkBuf, 0x5c) = 0;
                FB_U16_AT(g_FbWmWorkBuf, 0x60) = 0;
                FB_U16_AT(g_FbWmWorkBuf, 0x62) = peer_aid;
                FB_U16_AT(g_FbWmWorkBuf, 0x70) = my_role;
                FB_U16_AT(g_FbWmWorkBuf, 0x72) = FB_U16(state->connected_aid_bitmap);
                FB_U16_AT(g_FbWmWorkBuf, 0x6a) = 0xffff;
                FB_U16_AT(g_FbWmWorkBuf, 0x8c) = extra;
                FbMi_CpuCopy8(mac_addr, g_FbWmPortMacBuf, 6);
                if (payload)
                    FbMi_CpuCopy16(payload, g_FbWmPortPayloadBuf, 24);
                else
                    FbMi_CpuFill16(0, g_FbWmPortPayloadBuf, 24);
                FB_U16_AT(g_FbWmWorkBuf, 0x90) = FB_IS_ZERO(my_role) ? max_send : max_recv;
                FB_U16_AT(g_FbWmWorkBuf, 0x92) = FB_IS_ZERO(my_role) ? max_recv : max_send;

                for (port_idx = 0; port_idx < 16; port_idx++) {
                    FB_U16_AT(g_FbWmWorkBuf, 0x56) = port_idx;
                    if (state->port_cb[port_idx]) {
                        FB_U32_AT(g_FbWmWorkBuf, 0x6c) = FB_U32(state->port_cb_arg[port_idx]);
                        state->port_cb[port_idx](g_FbWmPortEventBuf);
                    }
                }
            }
        }
    }

    FbDC_InvalidateRange(state->fifo7to9, 0x100);
    FbWm_ReleaseFifoBuf();
    if (message != FB_U8_PTR(state->fifo7to9)) {
        FB_U16_AT(message, 0) |= 0x8000;
        FbDC_FlushRange(message, 0x100);
    }
}
