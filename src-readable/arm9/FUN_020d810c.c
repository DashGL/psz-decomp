// FUN_020d810c - readable. matched: src/arm9/FUN_020d810c.c
/* Intern a key/value string pair and insert it into a server's key hash table. */
#include "psz_upper_v5.h"

s32 SbServer_AddKeyValue(SbServer *server, const char *key_str, const char *val_str)
{
    const char *pair[2];
    pair[0] = SbString_Intern(0, key_str);
    pair[1] = SbString_Intern(0, val_str);
    return GsTable_Enter(server->key_table, pair);
}
