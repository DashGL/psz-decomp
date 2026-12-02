// FUN_0206a488 - readable. matched: src/arm9/FUN_0206a488.c
/* Unlink and flush all wave-archive link nodes attached to a sound bank under the sound mutex. */
#include <psz_nns_g3d.h>

void SND_ClearBankWaveLinks(SndBankData *bank)
{
    SndWaveArcLink *link_node, *next_link;

    SND_LockMutex();
    link_node = bank->wave_arc_link;
    while (link_node) {
        next_link = link_node->next;
        link_node->wave_arc = 0;
        link_node->next = 0;
        DC_StoreRange(link_node, sizeof(SndWaveArcLink));
        link_node = next_link;
    }
    SND_UnlockMutex();
}
