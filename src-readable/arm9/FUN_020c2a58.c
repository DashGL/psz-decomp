// FUN_020c2a58 - readable. matched: src/arm9/FUN_020c2a58.c
/* Release an occupied sprite bank slot's VRAM handle, clear its 4KB buffer, and reset its fields. */
#include <psz_engine_ext.h>

void SpriteBankSlot_Release(SpriteBankSlot *slot)
{
    void *vram_h;

    if (slot->slot_id != SPRITE_BANK_KEY_NONE && slot->key != SPRITE_BANK_SLOT_FREE) {
        vram_h = slot->vram_handle;
        if (vram_h)
            VramNodePool_FreeHandle(VramNodePool_GetInstance(), vram_h);
        Mem_FillZeroBytes(slot->res->vram_buf, 0, SPRITE_VRAM_CLEAR_SIZE);
        SpriteRes_ResetState(slot->res);
    }
    slot->slot_id = SPRITE_BANK_KEY_NONE;
    slot->key = SPRITE_BANK_SLOT_FREE;
    slot->flags_b = 0;
    slot->flags_a = 0;
    slot->flags_c = 0;
    slot->flags_e = 0;
    slot->flags_d = 0;
}
