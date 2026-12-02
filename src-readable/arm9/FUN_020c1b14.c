// FUN_020c1b14 - readable. matched: src/arm9/FUN_020c1b14.c
/* Clear the main sound heap and reset its recorded minimum level to zero. */
#include <psz_engine_v3.h>

void SoundMgr_ClearMainHeap(void)
{
    SndHeap_Clear(g_SoundMgr->main_heap);
    g_SoundMgr->main_heap_min_level = 0;
}
