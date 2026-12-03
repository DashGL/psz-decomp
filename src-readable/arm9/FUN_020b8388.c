// FUN_020b8388 - readable. matched: src/arm9/FUN_020b8388.c
/* Apply an incoming damage packet to a combat actor, handling invulnerability, evade/guard, lethal clamp, and hit reaction. */
#include "psz_arm9_final_d.h"

#pragma opt_propagation off

static inline bool has_dmg_flag(s16 flags, int mask)
{
    return (flags & mask) != 0;
}

static inline bool has_actor_flag(u32 flags, u32 mask)
{
    return (flags & mask) != 0;
}

#pragma always_inline on
static inline void copy_damage_packet(FdDamagePacket *dst, const FdDamagePacket *src)
{
    dst->hp_delta = src->hp_delta;
    dst->_unk02 = src->_unk02;
    dst->_unk04 = src->_unk04;
    dst->_unk06 = src->_unk06;
    dst->flags = src->flags;
    dst->_c0a = src->_c0a;
    dst->_c0b = src->_c0b;
    dst->_c0c = src->_c0c;
    dst->_c0d = src->_c0d;
    dst->_c0e = src->_c0e;
    dst->_u0f = src->_u0f;
    dst->_u10 = src->_u10;
    dst->_u11 = src->_u11;
    dst->_u12 = src->_u12;
    dst->_c13 = src->_c13;
    dst->_c14 = src->_c14;
    dst->severity = src->severity;
    dst->_c16 = src->_c16;
    dst->_c17 = src->_c17;
}

extern "C" void FdCombat_ApplyDamage(FdDamageActor *actor, FdDamagePacket *dmg, int *source_id)
{
    FdDamagePacket lethal_copy;
    int severity, max_hp, abs_delta, heavy_thresh, actor_id;
    s16 flags;
    int hp_delta, is_lethal, reaction, light_thresh;

    actor_id = actor->actor_id;
    if (FdActor_IsInvulnerable(actor)) {
        if (has_dmg_flag(dmg->flags, FD_DMG_FLAG_INVULN_NOTIFY))
            FdActor_NotifyInvulnHit(actor, 33);
        return;
    }

    flags = dmg->flags;
    if (has_dmg_flag(flags, FD_DMG_FLAG_EVADED)) {
        FdHud_PushDamagePopup(actor->hud_popup, actor_id, 0, 0, FD_REACTION_EVADE);
        return;
    }
    if (has_dmg_flag(flags, FD_DMG_FLAG_GUARDABLE) && has_actor_flag(actor->actor_flags, FD_ACTOR_FLAG_GUARDING)) {
        FdHud_PushDamagePopup(actor->hud_popup, actor_id, 0, 0, FD_REACTION_GUARD);
        return;
    }

    severity = dmg->severity;
    max_hp = actor->max_hp;
    hp_delta = dmg->hp_delta;
    is_lethal = (actor->current_hp + hp_delta <= 0) || has_dmg_flag(flags, FD_DMG_FLAG_INSTANT_KILL);

    if (has_dmg_flag(flags, FD_DMG_FLAG_NONLETHAL) || (has_dmg_flag(flags, FD_DMG_FLAG_SURVIVE_LETHAL) && is_lethal)) {
        hp_delta = -(actor->current_hp - 1);
        is_lethal = 0;
    }
    if (is_lethal) {
        copy_damage_packet(&lethal_copy, dmg);
        lethal_copy.hp_delta = FD_AS_S16(hp_delta);
        FdCombat_ApplyLethalHit(actor, &lethal_copy);
        return;
    }

    if (hp_delta < 0 && FdActor_IsPlayerSource(*source_id))
        actor->on_player_hit(hp_delta, max_hp);

    flags = dmg->flags;
    reaction = FD_REACTION_NONE;
    if (has_dmg_flag(flags, FD_DMG_FLAG_REACT)) {
        abs_delta = FdCrt_Abs(hp_delta);
        heavy_thresh = FD_FX_MUL(max_hp, 819);
        light_thresh = FD_FX_MUL(max_hp, 205);
        if (has_actor_flag(actor->actor_flags, FD_ACTOR_FLAG_SUPER_ARMOR))
            reaction = 0;
        else if (abs_delta >= heavy_thresh && severity >= 2)
            reaction = FD_REACTION_KNOCKDOWN;
        else if (abs_delta >= light_thresh && severity >= 1)
            reaction = has_dmg_flag(flags, FD_DMG_FLAG_STRONG_FLINCH) ? 2 : 1;
        else
            reaction = 0;
    } else if (hp_delta > 0)
        reaction = FD_REACTION_HEAL;

    if (reaction != FD_REACTION_NONE)
        FdHud_PushDamagePopup(actor->hud_popup, actor_id, FD_AS_S16(hp_delta), 0, FD_AS_U16(reaction));
    FdStatus_LogDamage(actor->status_mgr, dmg);
}
