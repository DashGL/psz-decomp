// FUN_02098cf4 - readable. matched: src/arm9/FUN_02098cf4.c
/* Equip an item key onto the requested party actor if different from current, canceling active action first. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int PartyCommand_EquipItemKey(G8PartyCmdRequest *req, G8ItemKey4 *new_key, int force)
{
    G8EquipKeyActor *target = G8_AS_EQUIP_KEY_ACTOR(G8PartyActor_FindById(req->actor_id));
    if (target) {
        if (force || (!G8ActionActor_IsLocked(target) && target->can_equip_key())) {
            G8ItemKey4 cur_key = target->equipped_key;
            u32 cur_hash = G8ItemKey_Hash(&cur_key);
            G8ItemKey4 cand_key = *new_key;
            if (cur_hash != G8ItemKey_Hash(&cand_key)) {
                if (G8Actor_IsActionActive(target)) {
                    G8PartyCmd_CancelAction(req);
                    req->cmd_state = 0;
                }
                target->equip_item_key(new_key);
                return 1;
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
