// FUN_02036c94 - readable. matched: src/arm9/FUN_02036c94.c
/* Spawn a stage actor's collision shape, copy its configured XZ bounds, and set active bit 0 if owned. */
#include <psz_stage_col.h>

void StageActor_SpawnCollider(StageActor *actor)
{
    StageColSpawnDesc desc;
    VecFx32 bounds;
    StageActorConfig *cfg;
    s32 spawn_flags = 0;

    if (STAGE_ENUM_TEST(actor->state_flags & STAGE_ACTOR_FLAG_WIDE_COL))
        spawn_flags = STAGE_COL_SPAWN_WIDE_MASK;
    StageColSpawnDesc_Init(&desc);
    desc.shape_kind = STAGE_COL_SPAWN_KIND_STD;
    actor->collider = StageCol_CreateCollider(&desc, spawn_flags, 0);
    cfg = actor->data_holder->config;
    bounds.x = cfg->col_radius_x;
    bounds.y = FX32_ONE;
    bounds.z = cfg->col_radius_z;
    actor->collider->bounds = bounds;
    if (actor->owner_link)
        actor->collider->flags |= 1;
}
