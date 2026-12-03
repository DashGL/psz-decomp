// FUN_020d806c - readable. matched: src/arm9/FUN_020d806c.c
/* Hash a ServerBrowsing interned string table entry by forwarding its string pointer. */
#include "psz_upper_v5.h"

void SbStringEntry_Hash(SbStringEntry *entry)
{
    SbString_Hash(entry->text);
}
