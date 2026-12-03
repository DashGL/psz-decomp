// FUN_0209495c - readable. matched: src/arm9/FUN_0209495c.c
/* Read packed equipment modifier bitfields via virtual interface and send the NPC action packet. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcActor_SendModifierAction(void *actor_raw, s32 action_id)
{
    NpcActionActor *actor = UIV7_AS_PTR(NpcActionActor, actor_raw);
    s32 item_words[4];

    if (actor && action_id != NPC_ACTION_NONE && actor->equip_iface.read_item_words(item_words)) {
        s32 mod_sum;
        if (actor->ready_flag < 0)
            actor->ready_flag = 0;
        actor->state_flags |= NPC_FLAG_ACTION_READY;
        mod_sum = UIV7_SUM_ITEM_MODS(item_words[1], item_words[2]);
        NpcNet_SendModifierAction(g_NpcActionNetQueue, actor->actor_id, action_id, mod_sum);
    }
}

#ifdef __cplusplus
}
#endif
