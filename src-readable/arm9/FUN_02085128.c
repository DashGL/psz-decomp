// FUN_02085128 - readable. matched: src/arm9/FUN_02085128.c
/* Copy palette block data into a party member slot when the slot index matches its bound ID. */
#include <psz_gameplay_v3.h>

void PartyMgr_SetSlotPalette(s32 slot_idx, void *palette_src)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        s32 byte_off = GP3_PARTY_SLOT_OFFSET(slot_idx);
        if (slot_idx == GP3_PARTY_SLOT_ID_AT(mgr, byte_off))
            Gp3_PartyCopyEquipBlock(GP3_PARTY_PALETTE_AT(mgr, byte_off), palette_src);
    }
}
