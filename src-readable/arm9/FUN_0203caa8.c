// FUN_0203caa8 - readable. matched: src/arm9/FUN_0203caa8.c
/* Step passive HP/PP regeneration, auto-revive countdown, and low-HP warning chime for the local player. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void LocalPlayer_UpdateRegenAndAlerts(char *player)
{
    int hp_rate, pp_rate, hp_gain, pp_gain, was_idle, race_type;

    if (FbPlayer_IsInCombat(player)) {
        FB_REGEN_TICK(player) = 0;
        FB_REGEN_IDLE_TICK(player) = 0;
    } else if (FB_REGEN_TICK(player) > 150) {
        was_idle = FB_REGEN_TICK(player) == FB_REGEN_IDLE_TICK(player);
        hp_rate = 0;
        pp_rate = 0;
        race_type = FB_REGEN_RACE(player);
        if (race_type == 2)
            hp_rate += was_idle ? 204 : 40;
        if (race_type == 1)
            pp_rate += was_idle ? 204 : 40;
        hp_gain = FbEquip_GetRegenBonus(FB_ADD_BYTES(player, 32), 0);
        pp_gain = FbEquip_GetRegenBonus(FB_ADD_BYTES(player, 32), 1);
        hp_gain += FB_REGEN_ROUND_MUL(FB_REGEN_MAX_HP(player), hp_rate);
        pp_gain += FB_REGEN_ROUND_MUL(FB_REGEN_MAX_PP(player), pp_rate);
        if (hp_gain > 0)
            FbPlayer_RecoverHp(player, FB_S16(hp_gain));
        if (pp_gain > 0)
            FbPlayer_RecoverPp(player, FB_S16(pp_gain));
        FB_REGEN_TICK(player) = 0;
        FB_REGEN_IDLE_TICK(player) = 0;
    }
    FB_REGEN_TICK(player)++;

    switch (FB_REGEN_ACTION(player)) {
    case 14: {
        u8 dead_ticks = FB_REGEN_DEAD_TIMER(player);

        if (!fb_not_gt60(dead_ticks) && dead_ticks != 255 && !FB_REGEN_CUR_HP(player)) {
            if (FB_REGEN_SELF(player)->CanAutoRevive() == 1) {
                FbPlayer_TriggerAction(player, 33);
                FB_REGEN_DEAD_TIMER(player) = 0;
            } else {
                if (FB_REGEN_ICON_PTR(player))
                    FbStatusIcon_SetVisible(FB_REGEN_ICON_PTR(player), 0);
                FB_REGEN_DEAD_TIMER(player) = 255;
            }
        }
        break;
    }
    case 0:
        FB_REGEN_IDLE_TICK(player)++;
        break;
    }

    if (!FbPlayer_IsInLobby(player) && FB_REGEN_BEEP_TIMER(player) >= 15) {
        if (FB_REGEN_CUR_HP(player) && FB_LOW_HP_ALERT(FB_REGEN_CUR_HP(player), FB_REGEN_MAX_HP(player)))
            FbSound_PlaySfxA(1, 29, 0, 0, -1);
        FB_REGEN_BEEP_TIMER(player) = 0;
    }
    FB_REGEN_BEEP_TIMER(player)++;
    if (FB_REGEN_DEAD_TIMER(player) < 254)
        FB_REGEN_DEAD_TIMER(player)++;
}

#ifdef __cplusplus
}
#endif
