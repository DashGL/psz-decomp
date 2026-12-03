// FUN_0208ca44 - readable. matched: src/arm9/FUN_0208ca44.c
//
// Dispatches incoming network player action commands (combos, techniques,
// guards, emotes, Photon Blast sync, and warp position broadcasts) to either
// the live remote actor or the cached party slot state.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void NetPlayerCmd_Dispatch(s16 *command)
{
    FcNetPosPacket packet;
    FcStoredPos stored;
    VecFx32 zero, position;
    FcNetActor *actor = FC_AS_NET_ACTOR(FC_PlayerGetBySlot(command[5]));

    if (actor) {
        if (fc_actor_is_type2(actor)) {
            switch (FC_AS_U16(command[4])) {
            case 0: FC_NetCmdAttackCombo(actor, command[2], 0, 0); break;
            case 1: FC_NetCmdAttackCombo(actor, command[2], 1, 0); break;
            case 2: FC_NetCmdAttackCombo(actor, command[2], 1, 1); break;
            case 3: FC_NetCmdSpecialMove(actor, command[2], command[3]); break;
            case 4: FC_NetCmdTechCast(actor, command[2], 0); break;
            case 5: FC_NetCmdGuard(actor, command[2]); break;
            case 6: actor->trigger_action6c(); break;
            case 7: FC_NetCmdEvade(actor, command[2]); break;
            case 8: FC_ActorIdleUpdate(actor); break;
            case 9: FC_NetCmdCancelAction(actor); break;
            case 10: FC_NetCmdEmoteA(actor); break;
            case 11: FC_NetCmdEmoteB(actor); break;
            case 12: FC_NetCmdRevive(actor); break;
            case 13: FC_NetCmdCollapse(actor); break;
            case 14: FC_ActorSetFinishCb(actor, FC_NetCmdFinishCb); break;
            case 15:
                if (command[5] != FC_PartyGetLocalSlotId())
                    actor->pb_gauge = 10000;
                break;
            case 18:
                if (command[5] != FC_PartyGetLocalSlotId())
                    FC_ActorClearPbGauge(actor);
                break;
            case 16: FC_ActorSetEmoteState(actor, command[2]); break;
            case 17:
                actor = FC_AS_NET_ACTOR(FC_PlayerGetLocal());
                if (!actor)
                    break;
                vec3_copy(&position, &actor->pos);
                FC_ActorSendPosSync(actor, &position);
                if (FC_ActorCanSendPos(actor)) {
                    FC_INIT_NET_POS_PACKET(packet);
                    {
                        VecFx32 *pos = &actor->pos;
                        packet.position.x = pos->x;
                        packet.position.y = pos->y;
                        packet.position.z = pos->z;
                    }
                    packet.angle = actor->yaw;
                    packet.flag = 0;
                    packet.actor = actor->warp_actor;
                    packet.id = actor->participant_id;
                    FC_NetEventSend(&packet);
                }
                if (actor->pb_gauge >= 10000)
                    FC_NetSendActorCmd(actor->net_ctx, actor->participant_id, 0, 0, 15);
                FC_ActorFlushNetState(actor);
                break;
            }
        }
    } else {
        switch (FC_AS_U16(command[4])) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
            FC_PartyCacheActionA(command[5], command[2]);
            break;
        case 4:
            FC_PartyCacheActionB(command[5], 0);
            break;
        case 6:
        case 16:
            FC_PartyCacheActionA(command[5], 0xffff);
            break;
        case 5:
            FC_PartyCacheActionB(command[5], command[2]);
            break;
        case 17: {
            int local = FC_PartyGetLocalSlotId();
            FC_PartyGetStoredPos(&stored, local);
            FC_MemZero(&zero, 12);
            zero.x = stored.x;
            zero.z = stored.z;
            FC_NetBroadcastWarpPos(local, &zero, stored.angle);
            break;
        }
        }
    }
}

#ifdef __cplusplus
}
#endif
