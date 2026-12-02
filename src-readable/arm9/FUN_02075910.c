// FUN_02075910 - readable. matched: src/arm9/FUN_02075910.c
/* Assemble and send a network equipment/emote synchronization packet for a player actor. */
#include <psz_game_v6.h>

void NetPlayer_SendEquipSync(G6PlayerActor *actor, G6NetEquipData *equip_data, G6NetEquipExtra *extra_data)
{
    G6NetEquipPacket pkt;

    pkt.type = 1;
    pkt.flags = 0;
    pkt.group = 0;
    pkt.subtype = 0;
    NetEquipData_Init(&pkt.data);
    pkt.group = 2;
    pkt.subtype = 25;
    pkt.type = 11;
    pkt.actor_id = -1;
    NetEquipData_Init(&pkt.data);
    pkt.extra.a = -1;
    pkt.extra.b = -1;
    pkt.extra.c[0] = -1;
    pkt.extra.c[1] = -1;
    pkt.extra.c[2] = -1;
    pkt.extra.c[3] = -1;
    pkt.actor_id = G6_AS_S32(actor->actor_id);
    pkt.data.h[0] = equip_data->h[0];
    pkt.data.h[1] = equip_data->h[1];
    pkt.data.h[2] = equip_data->h[2];
    pkt.data.h[3] = equip_data->h[3];
    pkt.data.h[4] = equip_data->h[4];
    pkt.data.b0[0] = equip_data->b0[0];
    pkt.data.b0[1] = equip_data->b0[1];
    pkt.data.b0[2] = equip_data->b0[2];
    pkt.data.b0[3] = equip_data->b0[3];
    pkt.data.b0[4] = equip_data->b0[4];
    pkt.data.u[0] = equip_data->u[0];
    pkt.data.u[1] = equip_data->u[1];
    pkt.data.u[2] = equip_data->u[2];
    pkt.data.u[3] = equip_data->u[3];
    pkt.data.b1[0] = equip_data->b1[0];
    pkt.data.b1[1] = equip_data->b1[1];
    pkt.data.b1[2] = equip_data->b1[2];
    pkt.data.b1[3] = equip_data->b1[3];
    pkt.data.b1[4] = equip_data->b1[4];
    pkt.extra.a = extra_data->a;
    pkt.extra.b = extra_data->b;
    pkt.extra.c[0] = extra_data->c[0];
    pkt.extra.c[1] = extra_data->c[1];
    pkt.extra.c[2] = extra_data->c[2];
    pkt.extra.c[3] = extra_data->c[3];
    NetMgr_SendPacket(&pkt);
}
