// FUN_0207404c - readable. matched: src/arm9/FUN_0207404c.c
//
// Advances the local wireless / Wi-Fi lobby state machine across connection
// setup, hosting/joining/matched-room commands, active session polling,
// disconnect handling, and error recovery.

#include "psz_arm9_final_c.h"

void WifiLobby_Update(FcWifiLobby *lobby)
{
    FcWifiProfile profile;
    u16 player_name[16];
    FcWifiPayload payload;
    int heap_free = 0, heap_max = 0;
    int arg_a, arg_b, cmd, flag, slot, state;
    u32 mask_a, mask_b;
    u64 rand_val;
    s16 check_val;
    FcWifiChild *child;

    FC_HeapQueryStats(&heap_free, &heap_max, 0, 0);
    lobby->child->vtbl->poll(lobby->child);
    child = lobby->child;
    state = lobby->state;
    switch (FC_AS_UINT(state)) {
    case 0:
        if (FC_WifiPopCommand(lobby, 0, 0) == 5) {
            player_name[0] = 0;
            FC_WifiBufReset(&profile);
            FC_WifiBufReset(&profile.data);
            FC_WifiBufReset(&payload);
            FC_MemSet(&payload, 0, 20);
            if (FC_SaveReadProfile(FC_SaveGetInstance(), &profile)) {
                FcWifiProfileData *pdata = &profile.data;
                FC_ProfileCopyName(pdata, player_name, 16);
                payload.b0 = pdata->b0;
                payload.b1 = pdata->b1;
                payload.extra = pdata->extra;
            }
            flag = (FC_NOT_ZERO(FC_WifiCheckFlagA(0)) || FC_NOT_ZERO(FC_WifiCheckFlagB(0)));
            rand_val = FC_WifiRngState[1] * FC_WifiRngState[0] + FC_WifiRngState[2];
            FC_WifiRngState[0] = rand_val;
            check_val = FC_AS_S16((((rand_val >> 32) * 48ULL) >> 32) + 1);
            if (flag)
                check_val *= 556;
            else
                check_val *= 561;
            payload.checksum = check_val;
            FC_WifiChildStartLink(lobby->child, player_name, &payload, FC_WifiGetChannel());
            lobby->state = 1;
        }
        break;
    case 1:
        if (child->link_state == 4)
            lobby->state = 2;
        break;
    case 2:
        FC_WifiLobbyTickIdle(lobby);
        arg_a = 0;
        arg_b = 0;
        cmd = FC_WifiPopCommand(lobby, &arg_a, &arg_b);
        switch (FC_AS_UINT(cmd)) {
        case 3:
            lobby->child->vtbl->close(lobby->child);
            lobby->state = 7;
            break;
        case 1:
            if (FC_WifiChildHostRoom(lobby->child) == 1) {
                FC_WifiNotifyHostStart();
                lobby->is_host = 1;
                FC_WifiLobbyResetSub(lobby);
                lobby->session_mode = 1;
                lobby->state = 3;
            } else
                lobby->state = 8;
            break;
        case 2:
            if (FC_WifiChildJoinRoom(lobby->child, arg_a) == 1) {
                FC_WifiNotifyJoinStart();
                lobby->is_host = 0;
                FC_WifiLobbyResetSub(lobby);
                lobby->session_mode = 1;
                lobby->state = 3;
            } else
                lobby->state = 8;
            break;
        case 6: {
            int val_a = arg_a;
            int val_b = arg_b;
            val_a &= 7;
            val_b &= 254;
            slot = FC_WifiMapRoomSlot(val_a);
            mask_a = (slot >= 0) ? FC_UBIT_SHIFT(slot) : 0;
            slot = FC_WifiMapRoomSlot(val_b);
            mask_b = (slot >= 0) ? FC_UBIT_SHIFT(slot) : 0;
            if (FC_WifiChildJoinMatched(lobby->child, val_a, val_b, mask_a, mask_b) == 1) {
                lobby->is_host = 0;
                FC_WifiLobbyResetSub(lobby);
                lobby->session_mode = 2;
                lobby->state = 4;
            } else
                lobby->state = 8;
            break;
        }
        case 9:
            FC_WifiLobbyResetSub(lobby);
            FC_WifiChildStopScan(lobby->child);
            FC_WifiChildBeginSearch(lobby->child);
            lobby->session_mode = 3;
            lobby->state = 6;
            break;
        }
        break;
    case 3:
    case 4:
        if (state == 3 && !FC_WifiIsParent() && FC_WifiHasLink() && !FC_WifiCheckPeerAlive(0)) {
            FC_WifiNotifySessionEnd();
            FC_WifiChildDisconnect(lobby->child);
            lobby->state = 8;
            break;
        }
        switch (lobby->child->link_state) {
        case 10:
            FC_WifiChildStopScan(lobby->child);
            FC_WifiLobbyOnConnected(lobby);
            lobby->state = 5;
            break;
        case 4:
            FC_WifiNotifySessionEnd();
            lobby->state = 8;
            break;
        case 7:
            break;
        default:
            cmd = FC_WifiPopCommand(lobby, 0, 0);
            switch (cmd) {
            case 7:
                if (FC_WifiIsParent() == 1) {
                    FC_WifiNotifySessionEnd();
                    FC_WifiChildLeaveHost(lobby->child);
                    lobby->state = 2;
                } else {
                    FC_WifiNotifySessionEnd();
                    FC_WifiChildDisconnect(lobby->child);
                    lobby->state = 2;
                }
                break;
            case 4:
                if (lobby->is_host && FC_WifiGetPeerCount(lobby) >= 2)
                    FC_WifiChildStartGame(lobby->child);
                break;
            }
            break;
        }
        break;
    case 5:
        FC_WifiLobbyTickActiveA(lobby);
        FC_WifiLobbyTickActiveB(lobby);
        cmd = FC_WifiPopCommand(lobby, 0, 0);
        switch (cmd) {
        case 8:
            FC_WifiChildDisconnect(lobby->child);
            lobby->state = 2;
            break;
        case 3:
            lobby->child->vtbl->close(lobby->child);
            lobby->state = 7;
            break;
        }
        break;
    case 6:
        if (FC_WifiPopCommand(lobby, 0, 0) == 8) {
            FC_WifiChildEndSearch(lobby->child);
            lobby->state = 2;
        }
        break;
    case 7:
        if (child->link_state == 0)
            lobby->state = 0;
        break;
    case 8:
        if (FC_WifiPopCommand(lobby, 0, 0) == 10) {
            FC_WifiSetErrorCode(0, 0);
            lobby->state = 2;
        }
        break;
    case 9:
        if (FC_WifiPopCommand(lobby, 0, 0) == 3) {
            lobby->child->vtbl->close(lobby->child);
            lobby->state = 7;
        }
        break;
    }
    if (lobby->idle_timer < 90)
        lobby->idle_timer++;
    if (lobby->tick_counter < 2)
        lobby->tick_counter++;
}
