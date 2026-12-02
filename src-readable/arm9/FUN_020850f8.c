// FUN_020850f8 - readable. matched: src/arm9/FUN_020850f8.c
/* Copy equipment block data into a party member slot when the slot index matches its bound ID. */
#include <psz_gameplay_v3.h>

void PartyMgr_SetSlotEquip(s32 slot_idx, void *equip_src)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        s32 byte_off = GP3_PARTY_SLOT_OFFSET(slot_idx);
        if (slot_idx == GP3_PARTY_SLOT_ID_AT(mgr, byte_off))
            Gp3_PartyCopyEquipBlock(GP3_PARTY_EQUIP_AT(mgr, byte_off), equip_src);
    }
}
