// FUN_020d90c8 - readable. matched: src/arm9/FUN_020d90c8.c
/* Intern a string in the ServerBrowsing string table, incrementing its refcount on hit. */
#include "psz_upper_v8.h"

const char *Sb_RefString(void *server_list, const char *text)
{
    SbStringRefEntry entry;
    SbStringRefEntry *existing;
    entry.str = text;
    existing = Gs_TableLookup(Sb_GetStringTable(server_list), &entry);
    if (existing) {
        existing->ref_count++;
        return existing->str;
    }
    entry.str = Gs_StrDup(text);
    entry.ref_count = 1;
    Gs_TableEnter(Sb_GetStringTable(server_list), &entry);
    return entry.str;
}
