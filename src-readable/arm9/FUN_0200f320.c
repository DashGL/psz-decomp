// FUN_0200f320 - readable. matched: src/arm9/FUN_0200f320.c
/* Initialize a sound heap section's dispose-block intrusive list with link offset 0. */
#include <psz_sdk_arm.h>

void NNSi_SndHeapInitSection(NnsFndList *block_list)
{
    NNS_FndInitList(block_list, 0);
}
