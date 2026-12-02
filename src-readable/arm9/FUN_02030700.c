// FUN_02030700 - readable. matched: src/arm9/FUN_02030700.c
/* Evaluate a stage trigger predicate by dispatching its member callback table via kind. */
#include <psz_stage_v4.h>

#ifdef __cplusplus
extern "C" {
#endif

int StageTriggerPred_Eval(StageTriggerPredV4 *pred)
{
    StageTriggerPredFnV4 handler = g_StageTriggerPredTableV4[pred->kind];
    return (pred->*handler)();
}

#ifdef __cplusplus
}
#endif
