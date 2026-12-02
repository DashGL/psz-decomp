// FUN_020a3274 - readable. matched: src/arm9/FUN_020a3274.c
/* Teleport each active party member whose warp slot is enabled to its destination vector. */
#include <psz_hud_sys.h>

void StageWarpPad_TeleportParty(StageWarpPadObj *warp_pad)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx <= STAGE_WARP_SLOT_LAST; slot_idx++) {
        if (slot_idx < STAGE_WARP_SLOT_COUNT && warp_pad->slot_active[slot_idx]) {
            void *actor_ptr = PartyActor_Resolve(PartyActorMgr_GetSlot(g_PartyActorMgr, slot_idx));
            if (actor_ptr && PartyActor_IsActive(actor_ptr))
                PartyActor_SetPosition(actor_ptr, &warp_pad->dest_pos[slot_idx]);
        }
    }
}
