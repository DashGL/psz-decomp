// FUN_0209c438 - readable. matched: src/arm9/FUN_0209c438.c
/* Initialize all four HUD party status card records and their linked four-slot sub-tables. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void *HudPartyCardBank_Ctor(HudPartyCardBank *bank)
{
    for (s32 card_idx = 0; card_idx < HUD_PARTY_CARD_COUNT; card_idx++) {
        bank->handles[card_idx] = 0;
        HudPartyCardRec *card = &bank->recs[card_idx];
        HudPartyCardSlot *slot = &bank->slots[card_idx];

        card->val_a = 0;
        card->val_b = 0;
        card->val_c = 0;
        card->val_d = 0;
        card->byte_a = 0;
        card->byte_b = 0;
        card->param_a = HUD_PARTY_CARD_DEF_PARAM_A;
        card->param_b = HUD_PARTY_CARD_DEF_PARAM_B;
        card->param_c = HUD_PARTY_CARD_DEF_PARAM_C;
        card->slot = slot;
        for (s32 sub_idx = 0; sub_idx < HUD_PARTY_CARD_SLOT_COUNT; sub_idx++) {
            slot->col_b[sub_idx] = -1;
            slot->col_c[sub_idx] = -1;
            slot->col_a[sub_idx] = -1;
        }
        slot->active_flag = 1;
    }
    return bank;
}

#ifdef __cplusplus
}
#endif
