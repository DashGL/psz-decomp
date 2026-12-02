// FUN_02098458 - readable. matched: src/arm9/FUN_02098458.c
/* Clear the embedded 120-byte NPC cooldown state block inside NpcAiMgr. */
#include <psz_net_ext.h>

void NpcAiMgr_ResetCooldownState(NpcAiMgr *ai_mgr)
{
    NpcCooldownState_Clear(&ai_mgr->cooldown_state);
}
