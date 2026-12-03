// FUN_020d2198 - readable. matched: src/arm9/FUN_020d2198.c
/* Look up a key in a GameSpy stats response string, returning an empty string if absent. */
#include "psz_upper_v3.h"

char *Gstats_ValueForKey(const char *input, const char *key)
{
    char *found = Gstats_FindValueForKey(input, key);
    return found ? found : g_GstatsEmptyString;
}
