// FUN_0206a718 - readable. matched: src/arm9/FUN_0206a718.c
/* PXI callback for ARM7 touch-panel responses: copies sampled coordinates
 * from system work memory, updates state/error flags, and invokes the user hook.
 */
#include "psz_arm9_final_b.h"

void TPi_PxiCallback(int tag, u32 data, int err) {
    u16 raw_word = FB_U16(data);
    u16 command = FB_U16((raw_word & 0x7f00) >> 8);
    int err_code;

    if (err) {
        g_FbTpWork.err_flg |= (1 << command);
        if (g_FbTpWork.callback)
            g_FbTpWork.callback(command, 4, 0);
        return;
    }

    if (command == 16) {
        g_FbTpWork.index++;
        if (g_FbTpWork.index >= g_FbTpWork.buf_size)
            g_FbTpWork.index = 0;
        fb_tp_copy_from_syswork(&g_FbTpWork.sampling_bufs[g_FbTpWork.index]);
        if (g_FbTpWork.callback)
            g_FbTpWork.callback(command, 0, FB_U8(g_FbTpWork.index));
        return;
    }

    if (!(data & 0x01000000))
        return;

    do {
        switch (FB_U8(raw_word & 0xff)) {
        case 0:
            switch (command) {
            case 0:
                fb_tp_copy_from_syswork(&g_FbTpWork.buf);
                g_FbTpWork.state = 0;
                break;
            case 1:
                g_FbTpWork.state = 2;
                break;
            case 2:
                g_FbTpWork.state = 0;
                break;
            default:
                break;
            }
            g_FbTpWork.command_flg &= ~(1 << command);
            if (g_FbTpWork.callback)
                g_FbTpWork.callback(command, 0, 0);
            return;

        case 4:
            err_code = 3;
            break;
        case 2:
            err_code = 1;
            break;
        case 3:
            err_code = 2;
            break;
        default:
            continue;
        }

        g_FbTpWork.err_flg |= (1 << command);
        g_FbTpWork.command_flg &= ~(1 << command);
        if (g_FbTpWork.callback)
            g_FbTpWork.callback(command, FB_U8(err_code), 0);
        return;
    } while (0);

    FbOs_Terminate();
}
