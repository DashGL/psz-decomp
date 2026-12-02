// FUN_0209b84c - readable. matched: src/arm9/FUN_0209b84c.c
/* Broadcast a trap activation packet with world position and param when unlocked and unsent. */
#include <psz_world_fx.h>

void StageTrapObj_BroadcastActivate(StageTrapObj *trap_obj)
{
    StageTrapSyncPacket pkt_buf;
    VecFx32 trap_pos;
    StageObjNetId net_id;
    u32 is_locked = WORLDFX_IS_NONZERO(trap_obj->net_owner->flags & STAGE_NET_FLAG_LOCKED);

    if (!is_locked && !(trap_obj->sync_flags & STAGE_TRAP_SYNC_FLAG_SENT)) {
        StageObj_ReadNetId(&net_id, trap_obj);
        StageTrapObj_BuildSyncPacket(&pkt_buf, &net_id, 1);
        trap_pos = trap_obj->pos;
        pkt_buf.pos_x = trap_pos.x;
        pkt_buf.pos_y = trap_pos.y;
        pkt_buf.pos_z = trap_pos.z;
        pkt_buf.trap_param = trap_obj->desc->trap_param;
        NetSession_SendPacket(&pkt_buf);
        trap_obj->sync_flags |= STAGE_TRAP_SYNC_FLAG_SENT;
    }
}
