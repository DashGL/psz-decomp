// FUN_02094a8c - readable. matched: src/arm9/FUN_02094a8c.c
/* Allocate a 796-byte network player actor from the actor pool and invoke its constructor. */
#include <psz_ui_v4.h>

NetPlayerActor *NetPlayerActor_Create(u32 spawn_a, u32 spawn_b, u32 spawn_c, u32 spawn_d)
{
    NetPlayerActor *alloc_actor = psz_new_pool(NET_PLAYER_ALLOC_BYTES);

    if (alloc_actor)
        alloc_actor = NetPlayerActor_Ctor(alloc_actor, spawn_a, spawn_b, spawn_c, spawn_d);
    return alloc_actor;
}
