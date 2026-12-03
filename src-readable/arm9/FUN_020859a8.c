// FUN_020859a8 - readable. matched: src/arm9/FUN_020859a8.c
//
// Ticks party manager timers and peer online states, builds the party HUD
// summary (names, HP, Photon Blast gauge, status ailments), updates ally
// minimap icons, and pushes the refreshed summary to the HUD controller.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyHud_UpdateSummary(void)
{
    int changed = 0;
    int slot_idx, flag_idx, row_idx;
    FcPartyActor *actor;
    FcPartySummary summary;

    if (FC_PartyMgr) {
        for (int timer_idx = 0; timer_idx < 8; timer_idx++) {
            if (FC_PartyMgr->timers[timer_idx].timer > 0) {
                FC_PartyMgr->timers[timer_idx].timer--;
                if (FC_PartyMgr->timers[timer_idx].timer == 0) {
                    FC_PartyMgr->timers[timer_idx].a = -1;
                    FC_PartyMgr->timers[timer_idx].b = -1;
                    FC_PartyMgr->timers[timer_idx].d = 0;
                    FC_PartyMgr->timers[timer_idx].timer = 0;
                    FC_PartyMgr->timers[timer_idx].c = 0;
                }
            }
        }
        for (int peer_idx = 0; peer_idx < 4; peer_idx++) {
            if (FC_PartyMgr->slots[peer_idx].actor && FC_PartyMgr->slots[peer_idx].conn_state == 2) {
                if (!FC_WifiCheckPeerAlive(FC_PartyMgr->slots[peer_idx].id))
                    changed = FC_PartySlotSetOffline(FC_PartyMgr->slots[peer_idx].id, 1);
                else if (FC_PartyMgr->slots[peer_idx].offline_flag)
                    changed = FC_PartySlotSetOffline(FC_PartyMgr->slots[peer_idx].id, 0);
            }
        }
    }

    FC_PartySummaryInit(&summary);
    if (FC_SessionIsOnline(FC_FieldSessionState))
        summary.count = FC_PartyGetOnlineCount() - 1;
    else
        summary.count = FC_PartyGetLocalCount() - 1;

    int hidden = 1;
    actor = FC_AS_PARTY_ACTOR(FC_PlayerGetLocal());
    if (actor) {
        if (FC_NOT_ZERO(actor->status_flags & 0x08000000))
            hidden = 1;
        else
            hidden = 0;
    }

    row_idx = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (FC_SessionIsOnline(FC_FieldSessionState)) {
            actor = FC_AS_PARTY_ACTOR(FC_PlayerGetBySlot(slot_idx));
            if (!actor)
                continue;
            int pid = actor->participant_id;
            if (pid == FC_PartyGetLocalSlotId())
                continue;
            if (FC_ActorIsHidden(actor))
                continue;
            FC_NameBufInit(summary.row[row_idx].name);
            FC_NameBufCopyFromActor(summary.row[row_idx].name, actor->name_data);
            summary.row[row_idx].maximum = actor->max_hp;
            summary.row[row_idx].current = actor->cur_hp;
            summary.row[row_idx].id = actor->participant_id;
            summary.row[row_idx].participant = actor->participant_id;
            if (actor->pb_gauge >= 10000)
                FC_HudSetPbFull(FC_HudMgrGetInstance(), summary.row[row_idx].participant);
            else
                FC_HudClearPbFull(FC_HudMgrGetInstance(), summary.row[row_idx].participant);
            if (FC_PlayerSlotActive(actor->participant_id)) {
                if (actor->is_type3() && !hidden) {
                    VecFx32 pos = actor->minimap_pos;
                    FC_MinimapUpdatePlayer(FC_MinimapGetInstance(), pos.x, pos.z, actor->yaw, actor->participant_id);
                }
            } else
                FC_MinimapHidePlayer(FC_MinimapGetInstance(), actor->participant_id);
            {
                u32 state[9];
                FC_StatusReadSnapshot(state, actor->ailment_ctx);
                summary.row[row_idx].value = FC_HitboxOwnerBusy(state);
                for (flag_idx = 0; flag_idx < 2; flag_idx++) {
                    int has_flag = !((actor->status_flags & 0x8000) == 0);
                    summary.row[row_idx].active[flag_idx] = has_flag ? 1 : FC_StatusGetFlag(state, flag_idx);
                }
            }
            row_idx++;
        } else {
            actor = FC_PartyMgr->slots[slot_idx].actor;
            if (!actor)
                continue;
            int pid = actor->participant_id;
            if (pid == FC_PartyGetLocalSlotId())
                continue;
            if (FC_ActorIsHidden(actor)) {
                FC_NameBufInit(summary.row[row_idx].name);
                FC_NameBufCopyFromActor(summary.row[row_idx].name, actor->name_data);
                summary.row[row_idx].maximum = actor->max_hp;
                summary.row[row_idx].current = actor->max_hp;
                summary.row[row_idx].id = actor->participant_id;
                summary.row[row_idx].participant = actor->participant_id;
                FC_HudClearPbFull(FC_HudMgrGetInstance(), summary.row[row_idx].participant);
                summary.row[row_idx].mode = 1;
            } else {
                FC_NameBufInit(summary.row[row_idx].name);
                FC_NameBufCopyFromActor(summary.row[row_idx].name, actor->name_data);
                summary.row[row_idx].maximum = actor->max_hp;
                summary.row[row_idx].current = actor->cur_hp;
                summary.row[row_idx].id = actor->participant_id;
                summary.row[row_idx].participant = actor->participant_id;
                if (actor->pb_gauge >= 10000)
                    FC_HudSetPbFull(FC_HudMgrGetInstance(), summary.row[row_idx].participant);
                else
                    FC_HudClearPbFull(FC_HudMgrGetInstance(), summary.row[row_idx].participant);
                if (FC_PlayerSlotActive(actor->participant_id)) {
                    int on_map = !((actor->status_flags & 0x01000000) == 0);
                    if (on_map == 1) {
                        VecFx32 pos = actor->minimap_pos;
                        FC_MinimapUpdatePlayer(FC_MinimapGetInstance(), pos.x, pos.z, actor->yaw, actor->participant_id);
                    }
                } else
                    FC_MinimapHidePlayer(FC_MinimapGetInstance(), actor->participant_id);
                {
                    u32 state[9];
                    FC_StatusReadSnapshot(state, actor->ailment_ctx);
                    summary.row[row_idx].value = FC_HitboxOwnerBusy(state);
                    for (flag_idx = 0; flag_idx < 2; flag_idx++) {
                        int has_flag = !((actor->status_flags & 0x8000) == 0);
                        summary.row[row_idx].active[flag_idx] = has_flag ? 1 : FC_StatusGetFlag(state, flag_idx);
                    }
                }
                summary.row[row_idx].mode = 0;
            }
            row_idx++;
        }
    }

    FC_HudApplyPartySummaryA(FC_HudMgrGetInstance(), &summary);
    FC_HudApplyPartySummaryB(FC_HudMgrGetInstance(), &summary);
    if (FC_SessionIsOnline(FC_FieldSessionState) && changed)
        FC_HudNotifyPartyChanged(FC_HudMgrGetInstance());
}

#ifdef __cplusplus
}
#endif
