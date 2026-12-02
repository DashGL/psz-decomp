// FUN_020968e0 - readable. matched: src/arm9/FUN_020968e0.c
/* Ensure the NPC data table and AI manager are initialized and apply sanitized formation and tactic. */
#include <psz_ui_v4.h>

void NpcPartyMgr_InitAiSystem(NpcPartyMgr *mgr)
{
    u32 party_mode;

    NpcDataTable_EnsureInit();
    NpcAiMgr_EnsureInit(&mgr->ai_mgr);
    party_mode = mgr->formation_mode;
    if (party_mode >= NPC_PARTY_SLOT_COUNT)
        party_mode = NPC_PARTY_FORMATION_DEFAULT;
    NpcAiMgr_SetPartyMode(mgr->ai_mgr, party_mode);
    party_mode = mgr->tactic_mode;
    if (Ui_IsTacticOutOfRange(party_mode))
        party_mode = NPC_PARTY_TACTIC_DEFAULT;
    NpcAiMgr_SetPartyMode(mgr->ai_mgr, party_mode);
}
