// FUN_02037610 - readable. matched: src/arm9/FUN_02037610.c
/* Dispatch a combat amount to the target actor's virtual handler and optionally spawn a scaled popup number. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void CombatAction_DispatchHit(G9CombatSource *source, u32 target_id, s32 amount, s32 kind, s32 popup_val)
{
    G9CombatTargetActor *target = G9_AS_COMBAT_TARGET(G9Actor_FindById(target_id));
    if (target) {
        target->ApplyCombatAmount(amount, kind, source->combat_mode == G9_COMBAT_MODE_CRIT);
        if (popup_val > 0) {
            void *popup_mgr;
            target->neg_amount_word = 0u - G9_AS_U16(popup_val);
            popup_mgr = G9DamageNumMgr_GetInstance();
            G9DamageNumMgr_SpawnPopup(popup_mgr, target->actor_id, G9_AS_U32(popup_val) << G9_DURATION_FX_SHIFT);
        }
    }
}

#ifdef __cplusplus
}
#endif
