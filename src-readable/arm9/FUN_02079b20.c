// FUN_02079b20 - readable. matched: src/arm9/FUN_02079b20.c
/* Tick gate gimmick cooldown, sync host state over the network, update animation, and refresh minimap icons. */
#include "psz_game_v8.h"

void GateGimmick_TickAndRadar(G8GateGimmick *gate)
{
    if (gate->cooldown > 0)
        gate->cooldown--;
    if (G8NetMode_IsHost(g_G8NetModeState) && G8_AS_U32(gate->active_state - 2) <= 1 && !(gate->flags & 1)) {
        if (G8Gate_NeedsSync(gate)) {
            u8 net_id[4];
            int sync_pkt[3];
            G8StageObj_GetNetId(net_id, gate);
            G8GateSyncPkt_Init(sync_pkt, net_id, 2);
            G8NetPacket_Send(sync_pkt);
            gate->flags |= 1;
        }
    }
    G8Gate_UpdateAnim(gate);
    if (!gate->active_state) {
        if (!gate->meta->gate_kind) {
            G8BossHud_ClearRadarIcon(G8BossHud_GetInstance(), 11);
            G8BossHud_ClearRadarIcon(G8BossHud_GetInstance(), 10);
        } else
            G8BossHud_ClearRadarIcon(G8BossHud_GetInstance(), 3);
    } else {
        int show_icon;
        int hide_icon = -1;
        VecFx32 gate_pos;
        if (!gate->meta->gate_kind) {
            if (G8Gate_IsUnlocked(gate)) {
                show_icon = 10;
                hide_icon = 11;
            } else {
                show_icon = 11;
                hide_icon = 10;
            }
        } else
            show_icon = 3;
        G8StageObj_GetPos(&gate_pos, gate);
        if (show_icon >= 0)
            G8BossHud_SetRadarPos(G8BossHud_GetInstance(), gate_pos.x, gate_pos.z, show_icon, 0);
        if (hide_icon >= 0)
            G8BossHud_ClearRadarIcon(G8BossHud_GetInstance(), hide_icon);
    }
    G8StageObj_BaseTick(gate);
}
