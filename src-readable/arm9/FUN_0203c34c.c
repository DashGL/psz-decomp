// FUN_0203c34c - readable. matched: src/arm9/FUN_0203c34c.c
/* Apply a signed HP delta clamped to [0, max_hp], sync if changed, and return the overflow magnitude. */
#include <psz_stage_v4.h>

s32 PlayerActor_AdjustHp(PlayerActorV4 *actor, s32 delta_hp)
{
    s32 hp_cap = actor->max_hp;
    s32 prev_hp = actor->cur_hp;
    s32 next_hp = STAGE_V4_ADD_CLAMP_SUM(prev_hp, delta_hp);
    s32 overflow = 0;
    if (next_hp < 0) {
        overflow = crt_abs_v4(next_hp);
        next_hp = 0;
    } else if (next_hp > hp_cap) {
        overflow = next_hp - hp_cap;
        next_hp = hp_cap;
    }
    actor->cur_hp = next_hp;
    if (next_hp != prev_hp)
        PlayerActor_SyncHpPacketV4(actor);
    return overflow;
}
