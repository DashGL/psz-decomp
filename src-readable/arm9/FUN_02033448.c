// FUN_02033448 - readable. matched: src/arm9/FUN_02033448.c
/* Enqueue a room-sync command (ID 11) into the stage command queue when running as local host. */
#include <psz_stage_v4.h>

s32 StageCmdQueue_EnqueueSyncRoom(void *queue, u32 room_val, u32 byte_a, u32 byte_b, u32 byte_c)
{
    StageCmd11PacketV4 pkt;
    if (GameConfig_IsLocalHostV4(g_GameLinkConfigV4)) {
        StageCmd_Init1ArgV4(&pkt, STAGE_CMD_SYNC_ROOM);
        pkt.value = room_val;
        pkt.param_x = byte_a;
        pkt.param_y = byte_b;
        pkt.param_z = byte_c;
        return StageCmdQueue_PushV4(queue, &pkt);
    }
    return 0;
}
