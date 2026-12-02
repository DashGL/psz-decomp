// FUN_0209d668 - readable. matched: src/arm9/FUN_0209d668.c
/* Broadcast switch activation once when non-host and arm trigger_c if not yet ready. */
#include <psz_world_fx.h>

void StageSwitchObj_BroadcastActivate(StageSwitchObj *switch_obj)
{
    StageObjNetId net_id;
    StageNetSyncPacket pkt_buf;
    u32 is_host = 1;

    if (!(switch_obj->net_owner->flags & STAGE_NET_FLAG_HOST))
        is_host = 0;
    if (!is_host && !(switch_obj->sync_flags & STAGE_SWITCH_SYNC_FLAG_SENT)) {
        StageObj_ReadNetId(&net_id, switch_obj);
        StageSwitchObj_BuildSyncPacket(&pkt_buf, &net_id, 0);
        NetSession_SendPacket(&pkt_buf);
        switch_obj->sync_flags |= STAGE_SWITCH_SYNC_FLAG_SENT;
        if (!StageObjChild_IsReady(&switch_obj->trigger_c))
            StageObjChild_Arm(&switch_obj->trigger_c, 1, 0);
    }
}
