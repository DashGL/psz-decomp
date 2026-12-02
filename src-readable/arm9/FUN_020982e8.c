// FUN_020982e8 - readable. matched: src/arm9/FUN_020982e8.c
/* Route an incoming actor event either to the player notification helper or the NPC event handler. */
#include <psz_ui_v5.h>

void NpcPartyAi_HandleActorEvent(void *mgr, s32 actor_id, s32 event_mode)
{
    if (ActorId_IsPlayer(actor_id)) {
        ActorCmd_NotifyPlayer(actor_id);
        return;
    }
    if (ActorId_IsNpc(actor_id)) {
        void *npc_entry = ActorCmd_FindNpcEntry(actor_id);
        if (npc_entry)
            NpcPartyAi_ProcessNpcEvent(mgr, npc_entry, event_mode);
    }
}
