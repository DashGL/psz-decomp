// FUN_020c212c - readable. matched: src/arm9/FUN_020c212c.c
/* Release any of the 8 sprite bank slots matching bank_key, allocating missing slots, then free VRAM by key. */
#include <psz_engine_ext.h>

void SpriteBank_PurgeKey(SpriteBankOwner *bank_owner, s32 bank_key)
{
    s32 slot_idx = 0;

    do {
        SpriteBankSlot *slot = bank_owner->slots[slot_idx];

        if (slot) {
            if (bank_key == slot->key && slot->slot_id >= 0)
                SpriteBankSlot_Release(slot);
        } else {
            slot = psz_new(sizeof(SpriteBankSlot));
            if (slot)
                slot = SpriteBankSlot_Init(slot);
            bank_owner->slots[slot_idx] = slot;
        }
        slot_idx++;
    } while (slot_idx < SPRITE_BANK_SLOT_COUNT);
    VramNodePool_FreeByKey(VramNodePool_GetInstance(), bank_key);
}
