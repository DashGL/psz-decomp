// FUN_02065c18 - readable. matched: src/arm9/FUN_02065c18.c
/* Reset the DTCM IRQ wait thread queue head and tail pointers to empty. */
#include <psz_nitro_arm_v2.h>

void OSi_InitIrqQueue(void)
{
    Vu32 *queue_words = OS_DTCM_IRQ_QUEUE_WORDS();
    queue_words[1] = 0;
    queue_words[0] = 0;
}
