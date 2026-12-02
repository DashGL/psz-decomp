// FUN_020971dc - readable. matched: src/arm9/FUN_020971dc.c
/* Roll a 0..99 percentage check against a trigger record and queue its timed AI action on success. */
#include <psz_ui_v4.h>

void NpcActionCtrl_TryRollAction(NpcActionCtrl *ctrl, const NpcTriggerRecord *trig)
{
    if (Ui_RollPercentBelow(Rng_NextMod(NPC_ROLL_PERCENT_MAX), trig->chance_pct))
        NpcAiMgr_QueueTimedAction(ctrl->ai_mgr, ctrl->slot_id, trig->action_id, 0);
}
