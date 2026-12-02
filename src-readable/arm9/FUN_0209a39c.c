// FUN_0209a39c - readable. matched: src/arm9/FUN_0209a39c.c
/* Set bit (1 << slot_idx) in a stage hit proxy's signed slot-mask byte when slot_idx is below 4. */
#include <psz_ui_v6.h>

void StageHitProxy_SetSlotBit(StageHitProxyObj *proxy, s32 slot_idx)
{
    if (slot_idx < STAGE_HIT_SLOT_LIMIT) {
        s32 bit_mask = UIV6_S8_BIT(slot_idx);
        proxy->slot_mask = proxy->slot_mask | bit_mask;
    }
}
