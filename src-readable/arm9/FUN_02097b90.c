// FUN_02097b90 - readable. matched: src/arm9/FUN_02097b90.c
/* Reset both words of an NpcActionPair structure to zero. */
#include <psz_net_ext.h>

void NpcActionPair_Reset(NpcActionPair *pair)
{
    pair->first = 0;
    pair->second = 0;
}
