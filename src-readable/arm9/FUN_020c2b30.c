// FUN_020c2b30 - readable. matched: src/arm9/FUN_020c2b30.c
/* Zero all 14 words of a 56-byte ScreenFadeBlock state structure. */
#include <psz_engine_ext.h>

void ScreenFade_ClearBlock(ScreenFadeBlock *block)
{
    block->words[0] = 0;
    block->words[1] = 0;
    block->words[2] = 0;
    block->words[3] = 0;
    block->words[4] = 0;
    block->words[5] = 0;
    block->words[6] = 0;
    block->words[7] = 0;
    block->words[8] = 0;
    block->words[9] = 0;
    block->words[10] = 0;
    block->words[11] = 0;
    block->words[12] = 0;
    block->words[13] = 0;
}
