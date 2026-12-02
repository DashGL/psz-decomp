// FUN_020837e8 - readable. matched: src/arm9/FUN_020837e8.c
/* Return field actor slot 4 if present and its nested type descriptor tag equals 61 (boss). */
#include <psz_gameplay_v5.h>

FieldEnemyActor *FieldActor_GetBossActor(void)
{
    FieldEnemyActor *enemy = FieldActorEntry_AsEnemy(FieldActorTable_GetEntry(g_FieldActorTable, BOSS_ACTOR_SLOT));

    if (enemy && **enemy->type_desc_ptr == BOSS_ACTOR_TYPE_TAG)
        return enemy;
    return 0;
}
