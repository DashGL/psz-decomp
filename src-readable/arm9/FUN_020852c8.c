// FUN_020852c8 - readable. matched: src/arm9/FUN_020852c8.c
/* Invoke the slot-35 notification callback on every active party member actor. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

void PartyMgr_NotifyAllActors(void)
{
    s32 slot_idx;

    if (g_PartyMgr) {
        for (slot_idx = 0; slot_idx < PARTY_SLOT_COUNT; slot_idx++) {
            PartyMgr *mgr = g_PartyMgr;
            PartyActor *actor = mgr->slots[slot_idx].actor;

            if (actor)
                actor->vtable->on_notify(actor);
        }
    }
}
