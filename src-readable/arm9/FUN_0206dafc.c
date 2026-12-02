// FUN_0206dafc - readable. matched: src/arm9/FUN_0206dafc.c
/* Check the active room's trigger group or clear counter, transitioning state when satisfied. */
#include <psz_gameplay_v5.h>

void FieldMissionCtrl_CheckRoomTrigger(FieldMissionCtrl *ctrl)
{
    MissionAreaRoomHeader *room_hdr = &ctrl->room_headers[ctrl->active_room_idx];
    s32 trig_offset = room_hdr->trigger_group;

    if (trig_offset == -1) {
        if (*ctrl->clear_counter_ptr == 0)
            MissionCtrl_OnRoomCleared(ctrl);
    } else {
        s32 grp_idx = room_hdr->first_group + trig_offset;
        MissionAreaGroup *grp = &ctrl->groups[grp_idx];

        if (GP5_ENUM_BOOL(!GP5_ENUM_BOOL(grp->trigger_flags & 1))) {
            ctrl->has_remote_peer = 0;
            if (ctrl->trigger_requested && NetOnline_IsMultiplayer(g_NetOnlineState)) {
                s32 local_peer = NetOnline_GetLocalPeerIdx(g_NetOnlineState);
                s32 peer_idx;

                for (peer_idx = 0; peer_idx <= 3; peer_idx++) {
                    if (peer_idx != local_peer && PartyMgr_IsSlotInCurrentArea(peer_idx)) {
                        ctrl->has_remote_peer = 1;
                        break;
                    }
                }
            }
            MissionCtrl_ChangeState(ctrl, 2);
        }
    }
    ctrl->trigger_requested = 0;
}
