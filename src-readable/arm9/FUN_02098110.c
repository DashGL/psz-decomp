// FUN_02098110 - readable. matched: src/arm9/FUN_02098110.c
/* Evaluate a candidate target's priority score via its virtual evaluator or the fallback target scorer. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 NpcAi_EvalTargetScore(void *target_mgr, s32 slot_idx, s32 target_id, void *query_ctx)
{
    s32 aux_out;

    if (TargetKind_UsesVirtualEval(target_id)) {
        TargetScoreEvaluator *evaluator = TargetScore_GetEvaluator(target_id);
        if (evaluator)
            return evaluator->eval_score(query_ctx, &aux_out, NpcTargetMgr_GetFilterMask(target_mgr, slot_idx));
        return 0;
    }
    return TargetScore_EvalFallback(target_id, query_ctx);
}

#ifdef __cplusplus
}
#endif
