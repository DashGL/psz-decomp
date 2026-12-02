// FUN_02095af0 - readable. matched: src/arm9/FUN_02095af0.c
/* Tick passive HP/PP regeneration counters for CAST and Newman players and apply periodic recovery. */
#include <psz_ui_v6.h>

void FieldPlayer_TickPassiveRegen(FieldPlayerActor *player)
{
    if (UiV6_PlayerIsRegenPaused(player)) {
        player->regen_ticks = 0;
        player->still_ticks = 0;
    } else if (player->regen_ticks > FIELD_PLAYER_REGEN_TICKS) {
        s32 stood_still = player->regen_ticks == player->still_ticks;
        s32 race_kind = player->race_kind;
        s32 hp_rate = 0;
        s32 pp_rate = 0;
        s32 hp_gain;
        s32 pp_gain;

        if (race_kind == FIELD_PLAYER_RACE_CAST)
            hp_rate += stood_still ? FIELD_PLAYER_REGEN_RATE_STILL : FIELD_PLAYER_REGEN_RATE_MOVING;
        if (race_kind == FIELD_PLAYER_RACE_NEWMAN)
            pp_rate += stood_still ? FIELD_PLAYER_REGEN_RATE_STILL : FIELD_PLAYER_REGEN_RATE_MOVING;
        hp_gain = UIV6_FX32_MUL_ROUND(player->max_hp, hp_rate);
        pp_gain = UIV6_FX32_MUL_ROUND(player->max_pp, pp_rate);
        if (hp_gain > 0)
            UiV6_PlayerRecoverHp(player, UIV6_TO_S16(hp_gain));
        if (pp_gain > 0)
            UiV6_PlayerRecoverPp(player, UIV6_TO_S16(pp_gain));
        player->regen_ticks = 0;
        player->still_ticks = 0;
    }
    player->regen_ticks++;
    switch (player->action_state) {
    case FIELD_PLAYER_STATE_IDLE:
        player->still_ticks++;
        break;
    case FIELD_PLAYER_STATE_SPECIAL_IDLE:
        break;
    }
}
