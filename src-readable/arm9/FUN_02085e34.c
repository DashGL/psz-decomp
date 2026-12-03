// FUN_02085e34 - readable. matched: src/arm9/FUN_02085e34.c
/* Reset all 4 party member slots, clear the 8 auxiliary tracking entries, and zero the per-slot sync buffers. */
#define G8_USE_ARM_CPUFILLFAST
#include "psz_game_v8.h"

void PartyMgr_ResetAllSlots(void *mgr_ptr)
{
    G8PartyResetMgr *mgr = G8_AS_PARTY_RESET_MGR(mgr_ptr);
    int idx;
    for (idx = 0; idx < G8_PARTY_SLOT_COUNT; idx++) {
        mgr->slots[idx].status = -1;
        mgr->slots[idx].actor_ptr = 0;
        mgr->slots[idx].flag_90 = 0;
        mgr->slots[idx].flag_91 = 0;
        G8PartySub_ResetA(mgr->slots[idx].sub_a);
        G8PartySub_ResetBC(mgr->slots[idx].sub_b);
        G8PartySub_ResetBC(mgr->slots[idx].sub_c);
    }
    mgr->active_index = -1;
    mgr->active_count = 0;
    for (idx = 0; idx < G8_PARTY_EXTRA_ENTRY_COUNT; idx++) {
        mgr->extra[idx].id_a = -1;
        mgr->extra[idx].id_b = -1;
        mgr->extra[idx].flag_09 = 0;
        mgr->extra[idx].value_0a = 0;
        mgr->extra[idx].flag_08 = 0;
    }
    mgr->state_25c = 0;
    mgr->state_25e = 0;
    for (idx = 0; idx < G8_PARTY_SLOT_COUNT; idx++) {
        G8_ArmCpuFillFast(0, mgr->block_8[idx], sizeof(mgr->block_8[idx]));
        mgr->tail_words[idx] = 0;
        G8_ArmCpuFillFast(0, mgr->block_12[idx], sizeof(mgr->block_12[idx]));
    }
}
