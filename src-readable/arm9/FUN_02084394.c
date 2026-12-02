// FUN_02084394 - readable. matched: src/arm9/FUN_02084394.c
/* Construct ItemParamDB: zero all 8 RelResourceSlots, set anti-piracy-gated
 * flags via DS Protect check (FUN_020c5c04), and load the 4 base .rel tables. */
#include <psz_item.h>

extern int FUN_020c5c04(int);

ItemParamDB *ItemParamDB_Ctor(ItemParamDB *db)
{
    RelResourceSlot *slot = db->slots;

    do {
        slot->raw_buf = 0;
        slot->table = 0;
        slot++;
    } while (slot < db->slots + 8);
    db->wpneqprm_zarc = 0;
    db->flag44 = 0x1f;
    db->flag45 = 0x1f;
    db->flag46 = 0x1f;
    db->flag47 = 0x1f;
    if (FUN_020c5c04(0))
        db->flag45 >>= 1;
    ItemParamDB_LoadAll(db->slots);
    return db;
}
