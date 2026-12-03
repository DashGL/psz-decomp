// FUN_020d8628 - readable. matched: src/arm9/FUN_020d8628.c
/* Release both interned strings in a ServerBrowsing key-value pair. */
#include "psz_upper_v3.h"

void SbKeyValue_FreePair(SbKeyValuePair *pair)
{
    SbServer_ReleaseKeyString(0, pair->key);
    SbServer_ReleaseKeyString(0, pair->value);
}
