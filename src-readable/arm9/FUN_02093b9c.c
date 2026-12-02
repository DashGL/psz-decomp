// FUN_02093b9c - readable. matched: src/arm9/FUN_02093b9c.c
/* Zero-initialize a text bank pair and allocate its primary and secondary text bank references. */
#include <psz_ui_v4.h>

TextBankPair *TextBankPair_Ctor(TextBankPair *pair)
{
    TextBankRef *bank_ref;

    Ui_ZeroMem(pair, TEXT_BANK_PAIR_BYTES);
    bank_ref = psz_new(TEXT_BANK_REF_BYTES);
    if (bank_ref)
        bank_ref = TextBankRef_Ctor(bank_ref, g_TextBankPathSecondary, TEXT_BANK_KEY_SECONDARY);
    pair->secondary = bank_ref;
    bank_ref = psz_new(TEXT_BANK_REF_BYTES);
    if (bank_ref)
        bank_ref = TextBankRef_Ctor(bank_ref, g_TextBankPathPrimary, TEXT_BANK_KEY_PRIMARY);
    pair->primary = bank_ref;
    return pair;
}
