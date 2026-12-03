// FUN_020d8158 - readable. matched: src/arm9/FUN_020d8158.c
/* Look up a string key in an SBServer hash table, falling back to default_val if missing or empty. */
#include "psz_upper_v8.h"

const char *Sb_ServerGetStringValue(SbServer *server, const char *key_name, const char *default_val)
{
    SbKeyValuePair query;
    SbKeyValuePair *found;
    const char *found_val;
    if (!server)
        Upper8_AssertFail(g_SbAssertServerExpr, g_SbAssertServerFile, g_SbAssertGetStrFunc, SB_ASSERT_GETSTR_LINE);
    if (!server)
        return 0;
    query.key = key_name;
    found = Gs_TableLookup(server->key_table, &query);
    if (!found || Upper8_StrLen(found_val = found->value) == 0)
        return default_val;
    return found_val;
}
