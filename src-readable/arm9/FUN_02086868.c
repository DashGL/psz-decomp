// FUN_02086868 - readable. matched: src/arm9/FUN_02086868.c
/* Read an actor's heading angle by dispatching on player, enemy, or NPC ID category. */
#include <psz_gameplay_v5.h>

s32 FieldActor_GetHeadingById(s32 actor_id, u16 *out_heading)
{
    if (FieldActor_IsPlayerId(actor_id)) {
        PlayerActor *player = FieldActorEntry_AsPlayer(FieldActorTable_GetEntry(g_FieldActorTableUnk, actor_id));

        if (player && PlayerActor_IsVisible(player)) {
            *out_heading = player->heading;
            return 1;
        }
    } else if (FieldActor_IsEnemyId(actor_id)) {
        FieldEnemyActor *enemy = FieldActorEntry_AsEnemy(FieldActorTable_GetEntry(g_FieldActorTableUnk, actor_id));

        if (enemy) {
            *out_heading = enemy->heading;
            return 1;
        }
    } else if (FieldActor_IsNpcId(actor_id)) {
        FieldNpcHeadingObj *npc = FieldActorEntry_AsNpc(FieldActorTable_GetEntry(g_FieldActorTableUnk, actor_id));

        if (npc) {
            *out_heading = GP5_AS_U16(npc->vtable->get_heading(npc));
            return 1;
        }
    }
    return 0;
}
