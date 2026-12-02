// FUN_02095858 - readable. matched: src/arm9/FUN_02095858.c
/* Record and apply a new positive damage value when it exceeds the actor's current peak damage. */
#include <psz_ui_v4.h>

s32 NetPlayerActor_ApplyPeakDamage(NetPlayerActor *actor, s32 dmg_value, s32 dmg_arg_a, s32 dmg_arg_b)
{
    if (dmg_value > 0 && dmg_value > actor->max_damage_value) {
        PlayerActor_RecordPeakDamage(actor, dmg_value, dmg_arg_a, dmg_arg_b);
        actor->max_damage_value = dmg_value;
        return 1;
    }
    return 0;
}
