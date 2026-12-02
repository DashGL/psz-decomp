// FUN_0207a070 - readable. matched: src/arm9/FUN_0207a070.c
/* Pack a technique sync packet with the active stage tag and transmit it. */
#include <psz_menu_sys.h>

void TechStage_BroadcastSyncPacket(void *sender_obj)
{
    TechSyncPacket packet;
    TechGlobalContext *global_ctx;
    TechNet_InitHeader(&packet, sender_obj);
    TechNet_FillSyncPayload(packet.payload_words, &packet, 1);
    global_ctx = g_TechGlobalCtx;
    packet.stage_tag = global_ctx->stage_tag;
    TechNet_SendPacket(packet.payload_words);
}
