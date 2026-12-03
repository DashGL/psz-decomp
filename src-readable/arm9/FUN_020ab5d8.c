// FUN_020ab5d8 - readable. matched: src/arm9/FUN_020ab5d8.c
/* Initialize a player actor's collision hit-trigger sphere and register it with the collision manager. */
#include <psz_ui_v7.h>

void PlayerActor_InitHitTrigger(PlayerHitTriggerActor *actor)
{
    VecFx32 hit_params;
    UiV7PairFx hit_info;

    actor->sphere_center_x = actor->pos_x;
    actor->sphere_center_z = actor->pos_z;
    actor->sphere_radius = PLAYER_HIT_RADIUS_FX;
    CollisionSphere_Set(actor->sphere_desc, &actor->sphere_center_x, actor->sphere_radius);
    CollisionVolume_Reset(&actor->vol_header);
    actor->vol_flags |= 1;
    actor->vol_header = 0;
    CollisionVolume_SetKind(&actor->vol_header, 1);
    CollisionShape_Copy(actor->vol_copy, actor->sphere_desc);
    actor->vol_radius = PLAYER_HIT_RADIUS_FX;
    hit_params = g_PlayerHitParams;
    hit_info.x = g_PlayerHitInfoTable[1];
    hit_info.y = g_PlayerHitInfoTable[2];
    hit_info.y = actor->actor_id;
    actor->collision_handle = UIV7_AS_PTR(void, CollisionMgr_Register(CollisionMgr_GetInstance(), &actor->vol_header, 1, &hit_params, &hit_info));
    CollisionMgr_SetActive(CollisionMgr_GetInstance(), UIV7_TO_S32(actor->collision_handle), 0);
}
