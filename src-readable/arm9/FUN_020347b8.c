// FUN_020347b8 - readable. matched: src/arm9/FUN_020347b8.c
/* Transition between old and next sub-model states, update visibility, bind animation, and optionally randomize phase. */
#include "psz_game_v9.h"

s32 SubModel_SwitchStateAnim(G9SubModelOwner *owner, void *anim_key, u8 *prev_state, u8 *next_state)
{
    s32 switched = 0;
    G9SubModelNode *next_node = G9_AS_SUBMODEL_NODE(G9SubModel_ResolveByState(owner, next_state));
    G9SubModelNode *prev_node = G9_AS_SUBMODEL_NODE(G9SubModel_ResolveByState(owner, prev_state));
    if (prev_node != next_node) {
        if (prev_node)
            prev_node->vis_flags &= ~G9_SUBMDL_FLAG_VISIBLE;
        switched = 1;
    }
    if (next_node) {
        void *anim_tbl;
        void *mgr;
        if (G9_ENUM_BOOL((next_state[5] & G9_STATE_FLAG_HIDE_BIT) == G9_STATE_FLAG_HIDE_BIT))
            next_node->vis_flags &= ~G9_SUBMDL_FLAG_VISIBLE;
        else
            next_node->vis_flags |= G9_SUBMDL_FLAG_VISIBLE;
        anim_tbl = 0;
        mgr = g_G9AnimTableMgr;
        if (mgr)
            anim_tbl = G9AnimTableMgr_Lookup(mgr, anim_key);
        if (anim_tbl) {
            u32 next_anim = G9AnimTable_GetAnimId(anim_tbl, next_state[7]);
            u32 prev_anim = G9AnimTable_GetAnimId(anim_tbl, prev_state[7]);
            if (switched || prev_anim != next_anim) {
                mgr = g_G9ModelMgr;
                if (mgr) {
                    G9ModelMgr_PlayAnim(mgr, next_node, next_anim);
                    if (owner->owner_flags & G9_OWNER_FLAG_RAND_PHASE) {
                        u32 anim_len = G9Model_GetAnimLength(next_node, 0);
                        u64 *rng = g_G9RngState64;
                        u64 rng_next = rng[1] * rng[0] + rng[2];
                        u32 sample;
                        s32 phase_frame;
                        rng[0] = rng_next;
                        sample = G9_LCG_SAMPLE_RAW(rng_next);
                        phase_frame = G9_LCG_SCALE_PHASE(sample, anim_len);
                        G9Model_SetAnimFrame(next_node, 0, phase_frame);
                    }
                }
            }
        }
    }
    return switched;
}
