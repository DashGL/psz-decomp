// FUN_0202f5c8 - readable. matched: src/arm9/FUN_0202f5c8.c
/* Handle WM_Reset completion in WCM, advancing phase transitions, connection retries, or WM shutdown. */
#include "psz_arm9_final_a.h"

void FaWcm_OnWmResetCallback(const u16 *cb_packet)
{
    u16 disc_reason;
    int wm_status;

    if (!cb_packet[1]) {
        g_FaWcmCtrl->reset_pending = 0;
        g_FaWcmCtrl->auth_state = 0;
        switch (g_FaWcmCtrl->phase) {
        case 5:
        case 6:
            FaWcm_SetPhase(3);
            FaWcm_NotifyEvent(1, 0, 0, 0x8f5);
            break;
        case 7:
            FaWcm_SetPhase(3);
            FaWcm_NotifyEvent(0, 0, 0, 0x8fb);
            break;
        case 8:
            disc_reason = g_FaWcmCtrl->disconnect_reason;
            g_FaWcmCtrl->disconnect_reason = 0;
            if (disc_reason == 18 && (g_FaWcmCtrl->bss_flags & 0x24) != 0x24) {
                u16 auth_mode;
                int power_save;
                g_FaWcmCtrl->bss_flags |= 0x24;
                auth_mode = FA_BOOL((g_FaWcmCtrl->option_flags & 0xc0000) == 0xc0000);
                power_save = FA_BOOL((g_FaWcmCtrl->option_flags & 0x30000) != 0x30000);
                wm_status = FaWm_StartConnectEx(
                    FaWcm_OnConnectCallback,
                    g_FaWcmCtrl->bss_desc_buf,
                    0,
                    power_save,
                    auth_mode
                );
                switch (wm_status) {
                case 2:
                    break;
                case 8:
                    FaWcm_SetPhase(12);
                    FaWcm_NotifyEvent(1, g_FaWcmCtrl->bss_desc_buf, disc_reason, 0x91c);
                    break;
                case 3:
                default:
                    FaWcm_SetPhase(11);
                    FaWcm_NotifyEvent(7, g_FaWcmCtrl->bss_desc_buf, disc_reason, 0x925);
                    break;
                }
            } else {
                FaWcm_SetPhase(3);
                FaWcm_NotifyEvent(1, g_FaWcmCtrl->bss_desc_buf, disc_reason, 0x92d);
            }
            break;
        case 9:
        case 12:
            FaWcm_SetPhase(3);
            FaWcm_NotifyEvent(0, g_FaWcmCtrl->bss_desc_buf, 1, 0x935);
            break;
        case 10:
            FaWcm_SetPhase(3);
            FaWcm_NotifyEvent(0, g_FaWcmCtrl->bss_desc_buf, 0, 0x93c);
            break;
        case 13:
            wm_status = FaWm_End(FaWcm_OnEndCallback);
            switch (wm_status) {
            case 2:
                break;
            case 8:
                FaWcm_SetPhase(12);
                FaWcm_NotifyEvent(1, 0, 0, 0x94a);
                break;
            case 3:
            default:
                FaWcm_SetPhase(11);
                FaWcm_NotifyEvent(7, 0, 0, 0x953);
                break;
            }
            break;
        default:
            FaWcm_SetPhase(11);
            FaWcm_NotifyEvent(7, 0, g_FaWcmCtrl->phase, 0x959);
            break;
        }
    } else {
        FaWcm_SetPhase(11);
        FaWcm_NotifyEvent(7, 0, 0, 0x960);
    }
}
