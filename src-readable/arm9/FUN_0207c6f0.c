// FUN_0207c6f0 - readable. matched: src/arm9/FUN_0207c6f0.c
/* Advance a kind-21 chain effect's hop counter and spawn the next chain link if below max hops. */
#include <psz_menu_sys.h>

int TechChain21_SpawnStep(TechChain21 *chain)
{
    TechEffectRequest next_req;
    if (!chain->finished) {
        chain->hop_count++;
        if (chain->max_hops > chain->hop_count) {
            TechRequest_Reset(&next_req);
            next_req.pos = chain->base.pos;
            next_req.owner_id = chain->base.owner_id;
            next_req.effect_kind = TECH_EFFECT_KIND_CHAIN21;
            return TechEffect_Dispatch(&next_req, chain->tech_level, chain->hop_count) != 0;
        }
        chain->finished = 1;
    }
    return 0;
}
