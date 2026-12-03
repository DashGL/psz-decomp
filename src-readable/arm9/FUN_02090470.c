// FUN_02090470 - readable. matched: src/arm9/FUN_02090470.c
/* Consume one Telepipe from inventory if allowed in the current room and broadcast its spawn packet. */
#include <psz_ui_v7.h>

s32 PlayerAction_DropTelepipe(ActionPlayerActor *player)
{
    TelepipeItemKey consume_key;
    TelepipeSpawnPacket spawn_pkt;
    VecFx32 actor_pos;

    if (player && RoomState_CanDropTelepipe(g_ActiveRoomState)) {
        TelepipeItemKey item_key;
        ItemKey_Make(&item_key, TELEPIPE_ITEM_GROUP, TELEPIPE_ITEM_ID);
        consume_key = item_key;
        if (Inventory_ConsumeItem(&consume_key, 1)) {
            RoomStateCtx *room_ctx;
            s8 *room_key_src;

            spawn_pkt.packet_kind = 1;
            spawn_pkt.flags_a = 0;
            spawn_pkt.sub_kind_a = 0;
            spawn_pkt.sub_kind_b = 0;
            spawn_pkt.owner_slot = -1;
            spawn_pkt._pad05 = 0;
            spawn_pkt.yaw = 0;
            spawn_pkt.pos_x = 0;
            spawn_pkt.pos_z = 0;
            RoomKey_Init(spawn_pkt.room_key);
            spawn_pkt.sub_kind_a = TELEPIPE_PKT_SUB;
            spawn_pkt.sub_kind_b = TELEPIPE_PKT_SUB;
            spawn_pkt.packet_kind = TELEPIPE_PKT_KIND;
            RoomKey_Reset(spawn_pkt.room_key);
            spawn_pkt.owner_slot = player->actor_id;
            spawn_pkt.yaw = player->facing_yaw;
            actor_pos = player->position;
            spawn_pkt.pos_x = actor_pos.x;
            spawn_pkt.pos_z = actor_pos.z;
            room_ctx = g_ActiveRoomState;
            room_key_src = room_ctx->room_key;
            spawn_pkt.room_key[0] = UIV7_VOLATILE_S8(room_ctx->room_key[0]);
            spawn_pkt.room_key[1] = room_key_src[1];
            spawn_pkt.room_key[2] = room_key_src[2];
            spawn_pkt.room_key[3] = room_key_src[3];
            NetTransport_Send(&spawn_pkt);
            return 1;
        }
    }
    return 0;
}
