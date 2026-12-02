// FUN_0209db30 - readable. matched: src/arm9/FUN_0209db30.c
/* Broadcast gate activation once when non-host and mark the gate sync-sent flag. */
#include <psz_world_fx.h>

void StageGateObj_BroadcastActivate(StageGateObj *gate_obj)
{
    if (!WORLDFX_FLAG_ENUM(gate_obj->net_owner->flags, STAGE_NET_FLAG_HOST)
        && !(gate_obj->sync_flags & STAGE_GATE_SYNC_FLAG_SENT)) {
        StageObjNetId net_id;
        StageNetSyncPacket pkt_buf;

        StageObj_ReadNetId(&net_id, gate_obj);
        StageGateObj_BuildSyncPacket(&pkt_buf, &net_id, 0);
        NetSession_SendPacket(&pkt_buf);
        gate_obj->sync_flags |= STAGE_GATE_SYNC_FLAG_SENT;
    }
}
