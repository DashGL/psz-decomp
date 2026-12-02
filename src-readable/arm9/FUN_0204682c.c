// FUN_0204682c - readable. matched: src/arm9/FUN_0204682c.c
/* Zero seven 32-bit state words in an effect animation record and return its pointer. */
#include <psz_stage_ext.h>

u32 *FxAnim_ClearStateWords(u32 *state_words)
{
    s32 word_idx;
    for (word_idx = 0; word_idx < FX_ANIM_CLEAR_WORDS; word_idx++)
        state_words[word_idx] = 0;
    return state_words;
}
