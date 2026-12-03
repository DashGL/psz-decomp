// FUN_020a98bc - readable. matched: src/arm9/FUN_020a98bc.c
//
// Applies an incoming combat result packet to a player: handles invincibility,
// guard/evade/revive flags, lethal HP thresholds, flinch/knockdown reactions,
// PP changes, Meseta deltas with SFX, and EXP gain popups.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerCombat_ReceivePacket(FcCombatPlayer *player, FcCombatPacket *packet, int *context)
{
    FcCombatPacket copy;
    VecFx32 sfx_pos;
    s16 screen[2];
    int severity, max_hp, magnitude, high_thresh, id, amount, lethal, flags, action, low_thresh;
    int *meseta_ptr;

    id = player->id;
    if (FC_SELECT_BOOL(player->flags & 0x08000000) &&
        (packet->amount < 0 || FC_SELECT_BOOL(packet->flags & 1)))
        return;
    if (FC_ActorIsDead(player)) {
        if (FC_SELECT_BOOL(packet->flags & 0x80))
            FC_PlayerApplyStagger(player, 0x21);
        return;
    }
    if (FC_SELECT_BOOL(packet->flags & 4)) {
        FC_NetSendActorCmd(player->net_ctx, id, 0, 0, 0xc);
        return;
    }
    if (FC_SELECT_BOOL(packet->flags & 0x200)) {
        if (FC_CombatCheckGuard(player, packet, context) || FC_SELECT_BOOL(player->flags & 0x00200000)) {
            FC_NetSendActorCmd(player->net_ctx, id, 0, 0, 0xd);
            return;
        }
    }

    severity = packet->b7;
    max_hp = player->max_hp;
    amount = packet->amount;
    lethal = 1;
    if (FC_AS_INT(player->cur_hp) + amount > 0 && !FC_SELECT_BOOL(packet->flags & 1))
        lethal = 0;
    if (FC_SELECT_BOOL(packet->flags & 0x20) || (FC_SELECT_BOOL(packet->flags & 0x10) && lethal)) {
        amount = -(FC_AS_INT(player->cur_hp) - 1);
        lethal = 0;
    }
    if (lethal) {
        FcCombatPacket *dst = &copy;
        const FcCombatPacket *src = packet;
        dst->amount = FC_VOL_LOAD_S16(src->amount);
        dst->second = src->second;
        dst->third = src->third;
        dst->fourth = src->fourth;
        dst->flags = src->flags;
        dst->b0 = src->b0;
        dst->b1 = src->b1;
        dst->b2 = src->b2;
        dst->b3 = src->b3;
        dst->b4 = src->b4;
        dst->u0 = src->u0;
        dst->u1 = src->u1;
        dst->u2 = src->u2;
        dst->u3 = src->u3;
        dst->b5 = src->b5;
        dst->b6 = src->b6;
        dst->b7 = src->b7;
        dst->b8 = src->b8;
        dst->b9 = src->b9;
        dst->amount = FC_AS_S16(amount);
        FC_PlayerHandleLethal(player, &copy);
        return;
    }

    if (amount < 0 && FC_ActorIdIsEnemy(context[0]))
        player->on_enemy_damage(amount, max_hp);

    flags = packet->flags;
    action = 0x13;
    if (FC_SELECT_BOOL(flags & 0x400)) {
        magnitude = FC_AbsInt(amount);
        high_thresh = FC_FX_MUL_ROUND(max_hp, 0x333);
        low_thresh = FC_FX_MUL_ROUND(max_hp, 0xcd);
        if (FC_SELECT_BOOL(player->flags & 0x100))
            action = 0;
        else if (magnitude >= high_thresh && severity >= 2)
            action = 7;
        else if (magnitude >= low_thresh && severity >= 1)
            action = FC_SELECT_BOOL(flags & 8) ? 2 : 1;
        else
            action = 0;
    } else if (packet->b2 != -1)
        action = 0xe;
    else if (amount > 0)
        action = 3;

    if (action != 0x13)
        FC_NetSendActorCmd(player->net_ctx, id, FC_AS_S16(amount), 0, FC_AS_U16(action));
    FC_CombatLogHpDelta(id, amount, 1);
    FC_StatusApplyPacket(player->status_ctx, packet);

    if (packet->second) {
        if (packet->second < 0)
            FC_PlayerDrainPp(player, packet->second);
        else
            FC_NetCmdSpecialMove(player, 0, packet->second);
    }

    meseta_ptr = &FC_SaveGetPlayer(FC_SaveGetInstance())->meseta;
    *meseta_ptr += packet->third;
    if (packet->third) {
        int sound = packet->third < 0 ? 0x1c : 0x16;
        VecFx32 *pos_ref = &player->pos;
        sfx_pos.x = player->pos.x;
        sfx_pos.y = pos_ref->y;
        sfx_pos.z = pos_ref->z;
        FC_WorldToScreen2D(screen, FC_ScreenProjMgrGet(), &sfx_pos, 0);
        FC_SfxPlay2D(1, sound, screen[0], screen[1], -1);
    }
    if (*meseta_ptr < 0)
        *meseta_ptr = 0;
    else if (*meseta_ptr > 99999999)
        *meseta_ptr = 99999999;

    if (packet->fourth > 0) {
        VecFx32 popup_pos = player->pos;
        FcFloatPopupEvent event;
        popup_pos.y = 0x1000;
        event.type = -1;
        event.value = 0;
        event.timer = 0x1e;
        event.a = 0;
        event.b = 0;
        event.c = 0x19;
        event.timer = 10;
        event.value = packet->fourth;
        event.pos.x = popup_pos.x;
        event.pos.y = popup_pos.y;
        event.pos.z = popup_pos.z;
        if (player->level < 100) {
            player->add_exp(packet->fourth);
            event.type = 8;
        } else
            event.type = 6;
        FC_PopupSpawnEvent(FC_PopupMgrGet(), &event);
    }
}

#ifdef __cplusplus
}
#endif
