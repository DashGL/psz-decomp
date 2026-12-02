// FUN_0203d2d8 - readable. matched: src/arm9/FUN_0203d2d8.c
/* Dispatch a player combat action using either default firing or lock-on targeted firing. */
#include <psz_stage_v5.h>

void PlayerActor_SelectTargetActionV5(PlayerActorV5 *actor, PlayerWeaponSlotSrcV5 *weapon_src, u32 action_arg)
{
    PlayerItemRec16V5 weapon = weapon_src->equipped;
    VecFx32 lock_pos;
    s32 weapon_kind;

    actor->yaw = actor->aim_yaw;
    weapon_kind = weapon.bytes[1];
    if (PLAYER_V5_RANGE_BOOL(weapon_kind, PLAYER_V5_WEAPON_GUN_MIN, PLAYER_V5_WEAPON_GUN_MAX)
        || weapon_kind == PLAYER_V5_WEAPON_SLICER)
        PlayerAction_RunDefaultV5(actor, action_arg);
    else if (PlayerActor_GetLockOnPosV5(actor, &lock_pos) == 1 && PlayerActor_HasValidLockOnV5(actor))
        PlayerAction_RunTargetedV5(actor, action_arg, &lock_pos);
    else
        PlayerAction_RunDefaultV5(actor, action_arg);
}
