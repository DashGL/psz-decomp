// FUN_0206e248 - readable. matched: src/arm9/FUN_0206e248.c
/* Activate every scheduled enemy in an 8-slot spawn group whose trigger frame has elapsed. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void EnemySpawnGroup_TickActivate(EnemySpawnOwner *owner)
{
    EnemySpawnGroup *grp = owner->group;
    u32 cur_frame = grp->elapsed_frames;

    for (s32 slot_idx = 0; slot_idx < ENEMY_SPAWN_GROUP_SLOTS; slot_idx++) {
        SpawnableEnemyEntity *enemy = grp->members[slot_idx];
        u16 due_frame = grp->spawn_frames[slot_idx];

        if (enemy && GP5_SELECT_BOOL(enemy->flags & 1) && cur_frame >= due_frame) {
            FieldEntity_ResetTransform(enemy);
            FieldEntity_Show(enemy);
            enemy->activate();
            FieldAudio_PlayActorCue(FieldAudio_GetInstance(), enemy->audio_cue, 1);
        }
    }
    grp->elapsed_frames++;
}

#ifdef __cplusplus
}
#endif
