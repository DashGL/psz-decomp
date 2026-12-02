// FUN_020510f4 - readable. matched: src/arm9/FUN_020510f4.c
/* Lock all active party actors (vtable slot 45) once and set the party-locked bit. */
#include <psz_combat.h>

void EnemyPoolMgr_LockPartyActors(EnemyPoolMgr *pool_mgr)
{
    if (!(pool_mgr->party_lock_flags & ENEMY_POOL_PARTY_LOCKED_BIT)) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx <= BATTLE_PARTY_LAST_SLOT; slot_idx++) {
            BattlePartyActor *member = PartyMgr_GetMemberActor(slot_idx);

            if (member)
                member->vtable->lock_actor(member);
        }
        pool_mgr->party_lock_flags |= ENEMY_POOL_PARTY_LOCKED_BIT;
    }
}
