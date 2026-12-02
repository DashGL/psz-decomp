// FUN_0204b4ec - readable. matched: src/arm9/FUN_0204b4ec.c
/* Run pre-release hook and free owned effect resource slots when the item key is non-empty. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void AuraFxBase_ReleaseOwnedResV5(AuraFxResOwnerCppV5 *fx)
{
    WeaponKey4V5 key_a;
    WeaponKey4V5 key_b;
    WeaponKey4V5 key_c;

    fx->OnBeforeRelease();
    {
        u32 word_sum = 0;
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < 3; slot_idx++)
            word_sum += fx->key_words[slot_idx];
        key_a = fx->item_key;
        if (AuraFx_IsEmptyItemKeyV5(key_a, word_sum))
            return;

        EffectRes_ReleaseSlotV5(fx->sub_res);
        key_b = fx->item_key;
        if (ItemKey_HasCategoryV5(&key_b, 0)) {
            key_c = fx->item_key;
            if (!ItemKey_HasCategoryV5(&key_c, 0) || ActorId_IsPlayerV5(fx->owner_id))
                return;
        }
        for (slot_idx = 0; slot_idx < FX_V5_DEFAULT_RES_SLOTS; slot_idx++) {
            void *res_ptr = fx->res_slots[slot_idx];
            if (res_ptr) {
                psz_delete_array(res_ptr);
                fx->res_slots[slot_idx] = 0;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
