// FUN_02094224 - readable. matched: src/arm9/FUN_02094224.c
/* Evaluate a QuestConditionRule against candidate_id and mode flags; return next_state or -1. */
#include <psz_msg_ui.h>

int QuestCondition_Eval(QuestConditionRule *cond_rule, int candidate_id, int flag_a, int flag_b)
{
    if (candidate_id < 0 || candidate_id != cond_rule->required_id)
        return -1;
    if ((cond_rule->mode == 0 && flag_a) || (cond_rule->mode == 1 && flag_b))
        return cond_rule->next_state;
    return -1;
}
