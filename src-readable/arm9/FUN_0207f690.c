// FUN_0207f690 - readable. matched: src/arm9/FUN_0207f690.c
/* Tick primary status ailment DoT and duration timers, apply periodic damage for kinds 0/4, and decay sub-timers. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void StatusAilment_TickTimers(G8StatusAilmentCtrl *ctrl)
{
    int sub_idx;
    if (ctrl->ailment_kind != -1) {
        if (ctrl->ailment_kind == 0 || ctrl->ailment_kind == 4) {
            ctrl->tick_timer -= FX32_ONE;
            if (ctrl->tick_timer <= 0) {
                G8DotDamageTarget *target;
                ctrl->tick_timer = G8Ailment_GetTickPeriod(ctrl, ctrl->ailment_kind, ctrl->ailment_level);
                target = G8_AS_DOT_TARGET(G8Actor_FindDamageTarget(G8Roster_GetActorId(g_G8PartyRoster, ctrl->owner_slot)));
                if (target) {
                    s16 dmg_val = G8_AS_S16(G8Ailment_GetTickDamage(ctrl, ctrl->ailment_kind, ctrl->ailment_level));
                    s16 dmg_payload[12];
                    G8DotDamageSource dmg_src;
                    G8DamagePayload_Reset(dmg_payload);
                    G8DamagePayload_Reset(dmg_payload);
                    dmg_payload[0] = -dmg_val;
                    dmg_payload[4] |= 0x400;
                    dmg_src.attacker_slot = -1;
                    dmg_src.owner_slot = -1;
                    dmg_src.flag_08 = -1;
                    dmg_src.flag_09 = -1;
                    dmg_src.damage_kind = -1;
                    dmg_src.flag_0b = -1;
                    dmg_src.attacker_slot = ctrl->owner_slot;
                    dmg_src.owner_slot = ctrl->owner_slot;
                    dmg_src.flag_08 = 0;
                    dmg_src.flag_09 = 0;
                    dmg_src.damage_kind = 2;
                    target->apply_dot_damage(dmg_payload, &dmg_src);
                }
            }
        }
        ctrl->total_timer -= FX32_ONE;
        if (ctrl->total_timer <= 0)
            G8Ailment_ClearPrimary(&ctrl->ailment_kind);
    }
    for (sub_idx = 0; sub_idx < 2; sub_idx++) {
        G8AilmentSubTimer *sub = &ctrl->sub[sub_idx];
        if (sub->active) {
            sub->remaining -= FX32_ONE;
            if (sub->remaining <= 0) {
                sub->remaining = 0;
                sub->active = 0;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
