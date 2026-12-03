// FUN_02060124 - readable. matched: src/arm9/FUN_02060124.c
/* Dispatch NitroSDK MultiBoot parent wireless events: peer connect/disconnect, beacon updates, and shutdown. */
#include "psz_arm9_final_b.h"

void MB_OnWmEvent(int event_id, FbMbEventData *event_data)
{
    switch (event_id) {
    case 21:
        FbMb_NotifyState(0, 1, event_data);
        break;
    case 0:
        if (event_data->aid && event_data->aid < 16)
            FbMb_NotifyState(event_data->aid, 2, event_data);
        break;
    case 1:
        if (event_data->aid && event_data->aid < 16) {
            u16 aid;
            s8 group_idx;

            g_FbMbWorkPtr->peer_param[event_data->aid - 1] = 0;
            FbMi_CpuFill8(&g_FbMbWorkPtr->peer_game_id[event_data->aid - 1], 0, 4);
            FbMi_CpuFill8(&g_FbMbWorkPtr->peers[event_data->aid - 1], 0, 22);
            FbMb_ResetChildBuf(event_data->aid);
            g_FbMbWorkPtr->peer_cmd[event_data->aid - 1] = 0;
            aid = event_data->aid;
            group_idx = g_FbMbWorkPtr->peer_group[aid - 1];
            if (group_idx != -1) {
                u32 group_off = FB_U8(group_idx) * 0x5d4;

                FB_MB_GROUP_U16_AT(group_off, 0x1d4e) &= ~(1 << aid);
                FB_MB_GROUP_U16_AT(group_off, 0x1d50) |= (1 << aid);
                g_FbMbWorkPtr->peer_group[aid - 1] = -1;
                FB_MB_GROUP_U16_AT(group_off, 0x1d4c) &= ~(1 << aid);
            }
            if (g_FbMbWorkPtr->active_mask & (1 << event_data->aid)) {
                g_FbMbWorkPtr->active_count--;
                g_FbMbWorkPtr->active_mask &= ~(1 << event_data->aid);
            }
            if (g_FbMbWorkPtr->peer_phase[event_data->aid - 1] == 8)
                FbMb_NotifyState(event_data->aid, 9, 0);
            FbMb_NotifyState(event_data->aid, 3, event_data);
            g_FbMbWorkPtr->peer_phase[event_data->aid - 1] = 0;
        }
        break;
    case 3:
        FbMb_HandleChildReq(event_data);
        break;
    case 17:
        break;
    case 25:
        FbMb_OnBeaconTimeout();
        break;
    case 28: {
        u8 slot_idx;
        u32 beacon_a, beacon_b, beacon_c;

        for (slot_idx = 0; slot_idx < 16; slot_idx++) {
            if (g_FbMbWorkPtr->groups[slot_idx].active && g_FbMbWorkPtr->groups[slot_idx].dirty_mask) {
                FbMb_UpdateBeaconEntries(g_FbMbWorkPtr->groups[slot_idx].buf, g_FbMbWorkPtr->peers,
                                         g_FbMbWorkPtr->groups[slot_idx].member_mask, g_FbMbWorkPtr->groups[slot_idx].dirty_mask);
                g_FbMbWorkPtr->groups[slot_idx].dirty_mask = 0;
            }
        }
        beacon_a = FbMb_GetSendParamA();
        beacon_b = FbMb_GetSendParamB();
        beacon_c = FbMb_GetSendParamC();
        FbMb_SendBeaconFrame(beacon_a, beacon_b, beacon_c);
        break;
    }
    case 255:
        switch (event_data->err_code) {
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            FbMb_SetError(0, 9);
            break;
        case 0:
        case 2:
        case 3:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            FbMb_SetError(0, 8);
            break;
        }
        break;
    case 256:
        switch (event_data->api_id) {
        case 0:
        case 7:
        case 8:
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
        case 21:
        case 25:
        case 29:
            FbMb_SetError(0, 9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
        case 12:
        case 16:
        case 19:
        case 20:
        case 22:
        case 23:
        case 24:
        case 26:
        case 27:
        case 28:
        default:
            FbMb_SetError(0, 8);
            break;
        }
        break;
    }

    if (event_id == 17) {
        void (*done_cb)(u32, u32, void *) = g_FbMbWorkPtr->callback;

        FbMi_CpuFill32(0, g_FbMbWorkPtr, 0x7d00);
        g_FbMbWorkPtr = 0;
        if (done_cb)
            done_cb(0, 12, 0);
    }
}
