// FUN_020605c4 - readable. matched: src/arm9/FUN_020605c4.c
/* Decode and handle an incoming MultiBoot child MP packet, advancing child entry, ready, ack, and boot phases. */
#define FB_SELF_020605C4
#include "psz_arm9_final_b.h"

void MB_HandleChildPacket(u8 *packet, u16 peer_aid)
{
    FbMbDecodedHdr decoded;
    FbMbChildPayload payload;
    u32 phase;

    if (!peer_aid || peer_aid > 15)
        return;

    u8 *payload_ptr = FbMb_DecodeChildHeader(packet + 10, &decoded, peer_aid);
    phase = g_FbMbWorkPtr->peer_phase[peer_aid - 1];

    switch (decoded.cmd) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
        break;
    case 7:
        if (phase == 2) {
            if (!payload_ptr)
                return;
            FbMi_CpuCopy8(payload_ptr, &payload, 29);
            g_FbMbWorkPtr->peer_game_id[peer_aid - 1] = payload.game_id;
            g_FbMbWorkPtr->peer_param[peer_aid - 1] = payload.req_param;
            FbMi_CpuCopy8(payload.user_info, &g_FbMbWorkPtr->peers[peer_aid - 1], 22);
            g_FbMbWorkPtr->peers[peer_aid - 1].hi = FB_U8(peer_aid);
            FbMb_NotifyState(peer_aid, 10, payload.user_info);
        }
        if (phase == 10) {
            u8 selected = payload_ptr[28];
            u8 member_count = 0;

            if (selected >= 16 || !g_FbMbWorkPtr->groups[selected].active ||
                g_FbMbWorkPtr->peer_game_id[peer_aid - 1] != FB_U32_AT(g_FbMbWorkPtr->groups[selected].resource, 20))
                g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 4;
            else {
                u8 bit_idx;

                for (bit_idx = 0; bit_idx < 16; bit_idx++) {
                    if (g_FbMbWorkPtr->groups[selected].member_mask & (1 << bit_idx))
                        member_count++;
                }
                if (member_count >= g_FbMbWorkPtr->groups[selected].resource[24]) {
                    g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 0;
                    FbMb_NotifyState(peer_aid, 11, 0);
                    return;
                }
            }
            switch (g_FbMbWorkPtr->peer_cmd[peer_aid - 1]) {
            case 3:
                if (g_FbMbWorkPtr->active_mask & (1 << peer_aid))
                    return;
                g_FbMbWorkPtr->active_count++;
                g_FbMbWorkPtr->active_mask |= (1 << peer_aid);
                g_FbMbWorkPtr->peer_group[peer_aid - 1] = selected;
                g_FbMbWorkPtr->groups[selected].member_mask |= (1 << peer_aid);
                g_FbMbWorkPtr->groups[selected].dirty_mask |= (1 << peer_aid);
                g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 0;
                FbMb_NotifyState(peer_aid, 5, 0);
                break;
            case 4:
                g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 0;
                FbMb_NotifyState(peer_aid, 4, 0);
                break;
            }
        }
        break;
    case 8:
        if (phase == 5)
            FbMb_NotifyState(peer_aid, 14, 0);
        else if (phase == 14) {
            if (g_FbMbWorkPtr->peer_cmd[peer_aid - 1] == 2) {
                u8 selected = FB_U8(g_FbMbWorkPtr->peer_group[peer_aid - 1]);

                g_FbMbWorkPtr->groups[selected].ready_mask |= (1 << peer_aid);
                g_FbMbWorkPtr->groups[selected].poll_counter = 0;
                g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 0;
                FbMb_NotifyState(peer_aid, 6, 0);
            }
        }
        break;
    case 9:
        if (phase == 6) {
            u8 selected = FB_U8(g_FbMbWorkPtr->peer_group[peer_aid - 1]);

            if (selected != 255) {
                g_FbMbWorkPtr->groups[selected].ack_cursor =
                    FB_U16(FbMb_UpdateBlockAck(g_FbMbWorkPtr->groups[selected].ack_cursor, decoded.ack_index));
                g_FbMbReadyMask |= (1 << selected);
            }
        }
        break;
    case 10:
        if (phase == 6) {
            u8 selected = FB_U8(g_FbMbWorkPtr->peer_group[peer_aid - 1]);

            if (selected != 255) {
                g_FbMbWorkPtr->groups[selected].ready_mask &= ~(1 << peer_aid);
                FbMb_NotifyState(peer_aid, 7, 0);
            }
        } else if (phase == 7) {
            if (g_FbMbWorkPtr->peer_cmd[peer_aid - 1] == 5) {
                g_FbMbWorkPtr->peer_cmd[peer_aid - 1] = 0;
                FbMb_NotifyState(peer_aid, 8, 0);
            }
        }
        break;
    }
}
